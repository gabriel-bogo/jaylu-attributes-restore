/* Restaurador de atributos (GTA VI), nucleo. 
 * Regras de niveis e barras portadas do Save Garage 1.69.1, (C) 2026 NotHGM, GNU GPL v3 (ver LICENSE e NOTICE).
 * Formato ASAV: alfizari/GTA-6-Save-decrypt. */
#include "nucleo.h"
#include "lz4.h"
#include "lz4hc.h"
#include "pecas.h"
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char g_erro[256];
static jmp_buf g_pulo;
static void parei(const char *f, ...) { va_list a; va_start(a, f); vsnprintf(g_erro, sizeof g_erro, f, a); va_end(a); longjmp(g_pulo, 1); }

/* ---------- memoria: tudo sai de blocos liberados no fim ---------- */
typedef struct Bloco { struct Bloco *ant; size_t uso, cap; } Bloco;
static Bloco *g_blocos;
static void *aloca(size_t n) {
  n = (n + 15) & ~(size_t)15;
  if (!g_blocos || g_blocos->uso + n > g_blocos->cap) {
    size_t cap = n > (4u << 20) ? n : (4u << 20);
    Bloco *b = malloc(sizeof(Bloco) + 16 + cap);
    if (!b) parei("sem memória");
    b->ant = g_blocos; b->uso = 0; b->cap = cap; g_blocos = b;
  }
  void *p = (uint8_t *)(((uintptr_t)(g_blocos + 1) + 15) & ~(uintptr_t)15) + g_blocos->uso;
  g_blocos->uso += n; memset(p, 0, n); return p;
}
static void libera_tudo(void) { while (g_blocos) { Bloco *a = g_blocos->ant; free(g_blocos); g_blocos = a; } }

/* ---------- somas e cifra ---------- */
uint32_t crc32_de(const uint8_t *p, size_t n) {
  uint32_t c = ~0u;
  while (n--) { c ^= *p++; for (int k = 0; k < 8; k++) c = c >> 1 ^ (c & 1 ? 0xedb88320u : 0); }
  return ~c;
}
static uint32_t u32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static void w32(uint8_t *p, uint32_t v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }
static uint64_t u64(const uint8_t *p) { return u32(p) | (uint64_t)u32(p + 4) << 32; }
static const uint8_t CHAVE[32] = {0x76,0xa1,0x50,0x74,0xd1,0xda,0xee,0xa8,0x7a,0x1d,0x19,0xef,0xac,0x61,0xe8,0xba,0xb3,0xcc,0xe5,0xa1,0x96,0x58,0xc5,0xf5,0xcb,0x99,0x8d,0x22,0x61,0x91,0x9e,0xb2};
static const uint8_t CONTA[16] = {0x63,0x70,0xed,0xc3,0xc5,0x8a,0xa5,0x6e,0xaa,0xc4,0x55,0x0b,0x68,0x55,0x6e,0x06};
static uint8_t SB[256], RK[240];
static uint8_t xt(uint8_t x) { return x << 1 ^ (x >> 7) * 0x1b; }
static void aes_prepara(void) {
  uint8_t p = 1, q = 1;
  do {
    p = p ^ (uint8_t)(p << 1) ^ (p & 0x80 ? 0x1b : 0);
    q ^= q << 1; q ^= q << 2; q ^= q << 4; if (q & 0x80) q ^= 9;
    SB[p] = q ^ (uint8_t)(q << 1 | q >> 7) ^ (uint8_t)(q << 2 | q >> 6) ^ (uint8_t)(q << 3 | q >> 5) ^ (uint8_t)(q << 4 | q >> 4) ^ 0x63;
  } while (p != 1);
  SB[0] = 0x63;
  memcpy(RK, CHAVE, 32); uint8_t rc = 1;
  for (int i = 32; i < 240; i += 4) {
    uint8_t t[4]; memcpy(t, RK + i - 4, 4);
    if (i % 32 == 0) { uint8_t x = t[0]; t[0] = SB[t[1]] ^ rc; t[1] = SB[t[2]]; t[2] = SB[t[3]]; t[3] = SB[x]; rc = xt(rc); }
    else if (i % 32 == 16) for (int k = 0; k < 4; k++) t[k] = SB[t[k]];
    for (int k = 0; k < 4; k++) RK[i + k] = RK[i - 32 + k] ^ t[k];
  }
}
static void aes_bloco(const uint8_t in[16], uint8_t s[16]) {
  uint8_t t[16];
  for (int i = 0; i < 16; i++) s[i] = in[i] ^ RK[i];
  for (int r = 1; r <= 14; r++) {
    for (int c = 0; c < 4; c++) for (int l = 0; l < 4; l++) t[4 * c + l] = SB[s[4 * ((c + l) & 3) + l]];
    for (int c = 0; c < 4; c++) {
      uint8_t *a = t + 4 * c, *o = s + 4 * c;
      if (r == 14) memcpy(o, a, 4);
      else { uint8_t x = a[0] ^ a[1] ^ a[2] ^ a[3]; for (int l = 0; l < 4; l++) o[l] = a[l] ^ x ^ xt(a[l] ^ a[(l + 1) & 3]); }
    }
    for (int i = 0; i < 16; i++) s[i] ^= RK[16 * r + i];
  }
}
static void ctr(uint8_t *p, size_t n) {
  uint8_t c[16], k[16]; memcpy(c, CONTA, 16); aes_prepara();
  for (size_t i = 0; i < n; i += 16) {
    aes_bloco(c, k);
    for (size_t j = 0; j < 16 && i + j < n; j++) p[i + j] ^= k[j];
    for (int j = 15; j >= 0 && !++c[j]; j--) ;
  }
}
static const uint32_t KS[64] = {
0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
static uint32_t rr(uint32_t x, int n) { return x >> n | x << (32 - n); }
static void sha_bloco(uint32_t st[8], const uint8_t *m) {
  uint32_t w[64], v[8];
  for (int i = 0; i < 16; i++) w[i] = (uint32_t)m[4*i] << 24 | m[4*i+1] << 16 | m[4*i+2] << 8 | m[4*i+3];
  for (int i = 16; i < 64; i++) { uint32_t x = w[i-15], y = w[i-2]; w[i] = w[i-16] + (rr(x,7) ^ rr(x,18) ^ x >> 3) + w[i-7] + (rr(y,17) ^ rr(y,19) ^ y >> 10); }
  memcpy(v, st, 32);
  for (int i = 0; i < 64; i++) {
    uint32_t e = v[4], a = v[0], t = v[7] + (rr(e,6) ^ rr(e,11) ^ rr(e,25)) + ((e & v[5]) ^ (~e & v[6])) + KS[i] + w[i];
    uint32_t u = (rr(a,2) ^ rr(a,13) ^ rr(a,22)) + ((a & v[1]) ^ (a & v[2]) ^ (v[1] & v[2]));
    v[7] = v[6]; v[6] = v[5]; v[5] = v[4]; v[4] = v[3] + t; v[3] = v[2]; v[2] = v[1]; v[1] = v[0]; v[0] = t + u;
  }
  for (int i = 0; i < 8; i++) st[i] += v[i];
}
static void sha_de(const uint32_t ini[8], const uint8_t *m, size_t n, uint8_t out[32]) {
  uint32_t st[8]; memcpy(st, ini, 32); size_t i = 0;
  for (; i + 64 <= n; i += 64) sha_bloco(st, m + i);
  uint8_t f[128] = {0}; size_t r = n - i, t = r + 9 <= 64 ? 64 : 128;
  memcpy(f, m + i, r); f[r] = 0x80; uint64_t bits = (uint64_t)(n + 64) * 8;
  for (int k = 0; k < 8; k++) f[t - 1 - k] = bits >> (8 * k);
  for (size_t k = 0; k < t; k += 64) sha_bloco(st, f + k);
  for (int k = 0; k < 8; k++) { out[4*k] = st[k] >> 24; out[4*k+1] = st[k] >> 16; out[4*k+2] = st[k] >> 8; out[4*k+3] = st[k]; }
}
static void selo(const uint8_t *m, size_t n, uint8_t out[32]) {
  static const uint32_t D[8] = {0x4710EAAA,0x037CCC2C,0x6F0951E4,0xF47E5CAB,0x4336B48A,0xD406CCBD,0xFFB06142,0x3AB12B69};
  static const uint32_t F[8] = {0x249F1D72,0x38AF7FB4,0xFB751A8B,0x18CC9974,0x1983CA88,0x9600194A,0x1F423665,0x81B17751};
  uint8_t t[32]; sha_de(D, m, n, t); sha_de(F, t, 32, out);
}
#define CAB 0x170
static uint32_t soma_cab(const uint8_t *h) {
  uint32_t x = 0x4BF672ED;
  for (int i = 0; i < CAB; i++) { int8_t c = i >= 0x160 && i < 0x164 ? 0 : (int8_t)h[i]; x += (uint32_t)(int32_t)c; x += x << 10; x ^= x >> 6; }
  x += x << 3; x ^= x >> 11; return x + (x << 15);
}
#define FALHA(...) do { snprintf(g_erro, sizeof g_erro, __VA_ARGS__); return -1; } while (0)
int asav_dec(const uint8_t *raw, size_t n, Bytes *j) {
  j->p = NULL; j->n = 0;
  if (n < CAB + 48 || memcmp(raw, "ASAV", 4)) FALHA("não é um save ASAV");
  uint32_t claro = u32(raw + 0x18), total = u32(raw + 0x1c), fim = u32(raw + 0x168);
  if (fim > n || fim < CAB + 48 || (fim - 32 - CAB) % 16 || total <= CAB || total > (64u << 20)) FALHA("cabeçalho do save fora do esperado");
  if (soma_cab(raw) != u32(raw + 0x160)) FALHA("soma do cabeçalho não confere");
  uint8_t t[32]; selo(raw, fim - 32, t);
  if (memcmp(t, raw + fim - 32, 32)) FALHA("selo do save não confere");
  size_t cn = fim - 32 - CAB; uint8_t *c = malloc(cn); if (!c) FALHA("sem memória");
  memcpy(c, raw + CAB, cn); ctr(c, cn); uint8_t e = c[cn - 1]; int ok = e >= 1 && e <= 16;
  for (int i = 0; ok && i < e; i++) ok = c[cn - 1 - i] == e;
  if (!ok || CAB + cn - e != claro) { free(c); FALHA("conteúdo do save não decifra"); }
  j->n = total - CAB; j->p = malloc(j->n + 1);
  if (!j->p) { free(c); FALHA("sem memória"); }
  int r = LZ4_decompress_safe((char *)c, (char *)j->p, (int)(cn - e), (int)j->n); free(c);
  if (r != (int)j->n) { free(j->p); j->p = NULL; FALHA("conteúdo do save não descomprime"); }
  j->p[j->n] = 0; return 0;
}
int asav_enc(const uint8_t *j, size_t jn, const uint8_t *modelo, uint64_t agora, Bytes *out) {
  int cap = LZ4_compressBound((int)jn); uint8_t *b = malloc(CAB + cap + 64); if (!b) FALHA("sem memória");
  int c = LZ4_compress_HC((const char *)j, (char *)b + CAB, (int)jn, cap, 9);
  if (c <= 0) { free(b); FALHA("não comprimiu"); }
  int e = 16 - c % 16; memset(b + CAB + c, e, e); ctr(b + CAB, c + e);
  uint32_t fim = CAB + c + e + 32; memcpy(b, modelo, CAB);
  w32(b + 0x18, CAB + c); w32(b + 0x1c, CAB + (uint32_t)jn); w32(b + 0x168, fim);
  uint64_t v = u64(modelo + 0x20) + 1; if (agora > v) v = agora;
  w32(b + 0x20, (uint32_t)v); w32(b + 0x24, v >> 32);
  w32(b + 0x160, soma_cab(b)); selo(b, fim - 32, b + fim - 32);
  out->p = b; out->n = fim; return 0;
}

/* ---------- JSON: arvore que guarda os textos originais ---------- */
typedef struct No { char t; const char *s; int n; struct No **f; const char **k; int *kn; int q, cap; } No; /* t: { [ " v */
static const char *g_c, *g_f;
static void pula(void) { while (g_c < g_f && (*g_c == ' ' || *g_c == '\n' || *g_c == '\r' || *g_c == '\t')) g_c++; }
static void poe(No *o, const char *k, int kn, No *v) {
  if (o->q == o->cap) {
    int c = o->cap ? o->cap * 2 : 4; No **f = aloca(c * sizeof *f); if (o->q) memcpy(f, o->f, o->q * sizeof *f); o->f = f;
    if (o->t == '{') {
      const char **kk = aloca(c * sizeof *kk); int *nn = aloca(c * sizeof *nn);
      if (o->q) { memcpy(kk, o->k, o->q * sizeof *kk); memcpy(nn, o->kn, o->q * sizeof *nn); }
      o->k = kk; o->kn = nn;
    }
    o->cap = c;
  }
  o->f[o->q] = v; if (o->t == '{') { o->k[o->q] = k; o->kn[o->q] = kn; } o->q++;
}
static No *le(int fundo) {
  pula(); if (g_c >= g_f || fundo > 64) parei("JSON fora do esperado");
  No *o = aloca(sizeof *o); char c = *g_c; const char *a = g_c;
  if (c == '"') {
    for (g_c++; g_c < g_f && *g_c != '"'; g_c++) if (*g_c == '\\') g_c++;
    if (g_c >= g_f) parei("texto sem fim no JSON");
    g_c++; o->t = '"'; o->s = a + 1; o->n = (int)(g_c - a) - 2;
  } else if (c == '{' || c == '[') {
    o->t = c; g_c++; pula(); char fim = c == '{' ? '}' : ']';
    if (g_c < g_f && *g_c == fim) { g_c++; return o; }
    for (;;) {
      const char *k = NULL; int kn = 0;
      if (c == '{') { No *x = le(fundo + 1); if (x->t != '"') parei("chave fora do esperado"); k = x->s; kn = x->n; pula(); if (g_c >= g_f || *g_c != ':') parei("JSON sem dois pontos"); g_c++; }
      poe(o, k, kn, le(fundo + 1)); pula();
      if (g_c < g_f && *g_c == ',') { g_c++; continue; }
      if (g_c < g_f && *g_c == fim) { g_c++; return o; }
      parei("JSON quebrado");
    }
  } else {
    while (g_c < g_f && !strchr(",]} \n\r\t", *g_c)) g_c++;
    if (g_c == a) parei("valor vazio no JSON");
    o->t = 'v'; o->s = a; o->n = (int)(g_c - a);
  }
  return o;
}
static No *le_tudo(const char *p, size_t n) { g_c = p; g_f = p + n; No *o = le(0); pula(); if (g_c != g_f) parei("sobra no fim do JSON"); return o; }
typedef struct { char *p; size_t n, cap; } Txt;
static void sai(Txt *t, const char *s, size_t n) {
  if (t->n + n > t->cap) { size_t c = (t->n + n) * 2 + 65536; char *p = aloca(c); if (t->n) memcpy(p, t->p, t->n); t->p = p; t->cap = c; }
  memcpy(t->p + t->n, s, n); t->n += n;
}
static void escreve_no(Txt *t, const No *o) {
  if (o->t == 'v') { sai(t, o->s, o->n); return; }
  if (o->t == '"') { sai(t, "\"", 1); sai(t, o->s, o->n); sai(t, "\"", 1); return; }
  sai(t, o->t == '{' ? "{" : "[", 1);
  for (int i = 0; i < o->q; i++) {
    if (i) sai(t, ",", 1);
    if (o->t == '{') { sai(t, "\"", 1); sai(t, o->k[i], o->kn[i]); sai(t, "\":", 2); }
    escreve_no(t, o->f[i]);
  }
  sai(t, o->t == '{' ? "}" : "]", 1);
}
static int eq(const char *s, int n, const char *z) { return n == (int)strlen(z) && !memcmp(s, z, n); }
static No *tenta(const No *o, const char *k) { if (!o || o->t != '{') return NULL; for (int i = 0; i < o->q; i++) if (eq(o->k[i], o->kn[i], k)) return o->f[i]; return NULL; }
static No *pega(const No *o, const char *k) { No *v = tenta(o, k); if (!v) parei("campo %s não encontrado", k); return v; }
static No *item(const No *o, int i) { if (o->t != '[' || i < 0 || i >= o->q) parei("lista fora do esperado"); return o->f[i]; }
static No *lista(No *v) { if (v->t == '{') v = pega(v, "$data"); if (v->t != '[') parei("esperava uma lista"); return v; }
static int inteiro(const No *v, long long *r) {
  if (v->t != 'v' || v->n < 1 || v->n > 20) return 0;
  char b[24]; memcpy(b, v->s, v->n); b[v->n] = 0; char *f; *r = strtoll(b, &f, 10); return !*f;
}
static long long num(const No *v) { long long r; if (!inteiro(v, &r)) parei("esperava um número inteiro"); return r; }
static void muda_num(No *v, long long x) { char *b = aloca(24); v->t = 'v'; v->n = snprintf(b, 24, "%lld", x); v->s = b; }
static void muda_txt(No *v, const No *de) { if (v->t != '"' || de->t != '"') parei("esperava texto"); v->s = de->s; v->n = de->n; }
static int mesmo_txt(const No *a, const No *b) { return a->t == b->t && a->n == b->n && !memcmp(a->s, b->s, a->n); }
static No *copia(const No *o) {
  No *c = aloca(sizeof *c); c->t = o->t; c->s = o->s; c->n = o->n;
  for (int i = 0; i < o->q; i++) poe(c, o->t == '{' ? o->k[i] : NULL, o->t == '{' ? o->kn[i] : 0, copia(o->f[i]));
  return c;
}

/* ---------- blocos do save ---------- */
enum { LOOK, INV, STATS, PHYS, CHAR_, NB };
static const uint32_t HB[NB] = {0x9653b39d, 0xd3f59a5e, 0x0635cbd9, 0x46f14889, 0x22a87829};
typedef struct { uint32_t h, x, y, off, sz; } Ent;
typedef struct { const uint8_t *j; size_t n; Ent *e; int q; int i[NB]; No *d[NB]; Txt orig[NB]; int avisos; } Save;
static void abre(Save *S, const uint8_t *j, size_t n) {
  memset(S, 0, sizeof *S); S->j = j; S->n = n;
  if (n < 16 || memcmp(j, "JSAV", 4)) parei("conteúdo não é JSAV");
  uint64_t q = (uint64_t)u32(j + 8) + u32(j + 12); if (!q || q > 4096 || 16 + 20 * q > n) parei("tabela de blocos fora do esperado");
  S->q = (int)q; S->e = aloca(q * sizeof(Ent)); size_t ant = 16 + 20 * q;
  for (int b = 0; b < NB; b++) S->i[b] = -1;
  for (int i = 0; i < S->q; i++) {
    const uint8_t *p = j + 16 + 20 * i; Ent *e = S->e + i;
    e->h = u32(p); e->x = u32(p + 4); e->y = u32(p + 8); e->off = u32(p + 12); e->sz = u32(p + 16);
    if (e->off < ant || (uint64_t)e->off + e->sz > n) parei("blocos do save fora de ordem");
    ant = (size_t)e->off + e->sz;
    for (int b = 0; b < NB; b++) if (e->h == HB[b]) { if (S->i[b] >= 0) parei("bloco repetido"); S->i[b] = i; }
  }
  for (int b = 0; b < NB; b++) {
    if (S->i[b] < 0) parei("bloco %08x não existe neste save", HB[b]);
    Ent *e = S->e + S->i[b]; S->d[b] = le_tudo((const char *)j + e->off, e->sz);
    Txt t = {0}; escreve_no(&t, S->d[b]); S->orig[b] = t;
    if (t.n != e->sz || memcmp(t.p, j + e->off, t.n)) parei("bloco %08x tem formato diferente do conhecido", HB[b]);
  }
}
static No *raiz(Save *S, int b) { static const char *K[NB] = {"$0x9653b39d","$0xd3f59a5e","$0x0635cbd9","$0x46f14889","$0x22a87829"}; return pega(pega(S->d[b], b == PHYS ? "$0x24d043f2" : "$0x7a47cb05"), K[b]); }

/* ---------- resumo ---------- */
static char *g_res; static size_t g_rn;
static void anota(const char *f, ...) {
  size_t u = strlen(g_res); if (u + 2 >= g_rn) return;
  if (u) { g_res[u++] = '\n'; g_res[u] = 0; }
  va_list a; va_start(a, f); vsnprintf(g_res + u, g_rn - u, f, a); va_end(a);
}

/* ---------- aparencia ---------- */
#define A1 "$0x65121749"
#define A2 "$0x3eaddcd7"
#define ITENS "$0xfb5bb20d"
static No *por_chave(No *l, const char *k) { l = lista(l); for (int i = 0; i < l->q; i++) { No *c = tenta(l->f[i], "$key"); if (c && eq(c->s, c->n, k)) return l->f[i]; } parei("registro %s não encontrado", k); return NULL; }
typedef struct { const No *a, *b; } Par;
typedef struct { Par *p; int n; } Pares;
static Pares pares_do_save(No *r) { No *l = lista(pega(r, ITENS)); Pares v = {aloca((l->q + 1) * sizeof(Par)), l->q}; for (int i = 0; i < l->q; i++) { v.p[i].a = pega(pega(l->f[i], A1), "$data"); v.p[i].b = pega(pega(l->f[i], A2), "$data"); } return v; }
static Pares pares_do_perfil(const No *l) { if (l->t != '[') parei("perfil fora do esperado"); Pares v = {aloca((l->q + 1) * sizeof(Par)), l->q}; for (int i = 0; i < l->q; i++) { v.p[i].a = item(l->f[i], 0); v.p[i].b = item(l->f[i], 1); if (v.p[i].a->t != '"' || v.p[i].a->n != 10 || v.p[i].b->t != '"' || v.p[i].b->n != 10) parei("peça inválida no perfil"); } return v; }
static int par_igual(Par x, Par y) { return mesmo_txt(x.a, y.a) && mesmo_txt(x.b, y.b); }
static int tem(Pares v, Par x) { for (int i = 0; i < v.n; i++) if (par_igual(v.p[i], x)) return 1; return 0; }
static void troca(const char *rot, No *r, Pares novo, const No *mod) {
  Pares v = pares_do_save(r); int ig = v.n == novo.n; for (int i = 0; ig && i < v.n; i++) ig = par_igual(v.p[i], novo.p[i]);
  if (ig) return;
  No *l = lista(pega(r, ITENS)); int s = 0, e = 0;
  for (int i = 0; i < v.n; i++) s += !tem(novo, v.p[i]);
  for (int i = 0; i < novo.n; i++) e += !tem(v, novo.p[i]);
  l->q = l->cap = 0;
  for (int i = 0; i < novo.n; i++) { No *y = copia(mod); muda_txt(pega(pega(y, A1), "$data"), novo.p[i].a); muda_txt(pega(pega(y, A2), "$data"), novo.p[i].b); poe(l, NULL, 0, y); }
  anota("%s (saem %d, entram %d)", rot, s, e);
}
static const No *camada(const No *cam, const No *peca) { for (int i = 0; i < cam->q; i++) if (cam->kn[i] == 8 && peca->n == 10 && !memcmp(cam->k[i], peca->s + 2, 8)) return cam->f[i]; return NULL; }
static int na_lista(const No *l, const char *s, int n) { for (int i = 0; i < l->q; i++) if (l->f[i]->n == n && !memcmp(l->f[i]->s, s, n)) return 1; return 0; }
static Pares corpo_jason(Pares ks, const No *PF) {
  const No *T = pega(PF, "tabelas"), *cam = pega(T, "camadas_corpo"), *ctl = pega(T, "camadas_controle"), *barb = pega(T, "barbeiro_jason");
  Pares c = pares_do_perfil(pega(pega(PF, "jason"), "corpo")), r = {aloca((ks.n + 1) * sizeof(Par)), 0};
  for (int i = 0; i < ks.n; i++) { const No *m = camada(cam, ks.p[i].a); if (!m || !na_lista(ctl, m->s, m->n)) r.p[r.n++] = ks.p[i]; }
  int f = -1, b = -1;
  for (int i = 0; i < r.n; i++) { if (camada(cam, r.p[i].a)) f = i; if (b < 0 && na_lista(barb, r.p[i].a->s + 2, 8)) b = i; }
  if (f < 0) parei("lista do Jason sem corpo reconhecido");
  int at = f + 1; if (b >= 0 && b < at) at = b;
  Pares v = {aloca((r.n + c.n + 1) * sizeof(Par)), 0};
  for (int i = 0; i < at; i++) v.p[v.n++] = r.p[i];
  for (int i = 0; i < c.n; i++) v.p[v.n++] = c.p[i];
  for (int i = at; i < r.n; i++) v.p[v.n++] = r.p[i];
  return v;
}
/* ---------- itens que a pessoa marca ---------- */
const char *ITEM_ID[NITEM] = {"rosto","corpo","cabelo","cor","barba","corbarba","maquiagem","unhas","tatuagens","piercings","banho","salvo","forca","folego","foco","saude","luta","peso","crime","rel"};
static const char *ITEM_NOME[NITEM] = {"rosto e pele","corpo","estilo do cabelo","cor do cabelo","estilo da barba","cor da barba","maquiagem","unhas","tatuagens","brincos e piercings","traje de banho","traje salvo","força","fôlego","foco","saúde","resistência na luta","peso","perfil criminal","relacionamento"};
static const No *g_cam, *g_ctl;   /* tabelas de camadas do corpo, do perfil aberto */
/* O padrao pode ter so alguns itens. No da Lucia, "visual" junta todos numa lista e "so" diz quais foram guardados; sem "so", valem todos. */
static int tem_visual(const No *P, int c) { if (!tenta(P, "visual")) return 0; const No *s = tenta(P, "so"); return !s || tenta(s, ITEM_ID[c]); }
static void tabelas(const No *PF) { const No *T = pega(PF, "tabelas"); g_cam = pega(T, "camadas_corpo"); g_ctl = pega(T, "camadas_controle"); }
static uint32_t hash_de(const No *x) { if (x->t != '"' || x->n != 10 || x->s[0] != '0' || x->s[1] != 'x') parei("peça inválida"); char b[9]; memcpy(b, x->s + 2, 8); b[8] = 0; char *f; uint32_t h = (uint32_t)strtoul(b, &f, 16); if (*f) parei("peça inválida"); return h; }
static int cat_de(int quem, const No *x) {   /* devolve o item (0 a 9) a que a peca pertence */
  static const uint8_t M[9] = {I_ROSTO, I_CABELO, I_COR, I_MAQUIAGEM, I_UNHAS, I_BARBA, I_CORBARBA, I_TATUAGEM, I_PIERCING};
  uint32_t h = hash_de(x); int a = 0, b = (int)(sizeof PECAS / sizeof *PECAS) - 1, c = 0;
  while (a <= b) { int m = (a + b) / 2; if (PECAS[m].h == h) { c = PECAS[m].c[quem]; break; } if (PECAS[m].h < h) a = m + 1; else b = m - 1; }
  if (c) return M[c];
  const No *l = camada(g_cam, x);
  if (quem) return l && na_lista(g_ctl, l->s, l->n) ? I_CORPO : I_ROSTO;
  return l || h == 0x760dbfbe || h == 0x77b53ccf ? I_CORPO : I_ROSTO;
}
static Pares vazia(int n) { Pares v = {aloca((n + 1) * sizeof(Par)), 0}; return v; }
/* base com as pecas da categoria c trocadas pelas de novo, no lugar da primeira retirada (ou no fim) */
static Pares troca_cat(int quem, Pares base, Pares novo, int c) {
  Pares v = vazia(base.n + novo.n); int pos = -1;
  for (int i = 0; i <= base.n; i++) {
    int e = i < base.n && cat_de(quem, base.p[i].a) == c;
    if (pos < 0 && (e || i == base.n)) { pos = v.n; for (int k = 0; k < novo.n; k++) if (cat_de(quem, novo.p[k].a) == c && !tem(v, novo.p[k])) v.p[v.n++] = novo.p[k]; }
    if (i < base.n && !e) v.p[v.n++] = base.p[i];
  }
  return v;
}
static int possui(Save *S, int quem, uint32_t h) {
  No *T = pega(item(pega(raiz(S, INV), "$0x789bdd41"), quem), "$0xfc8f2620"), *l = lista(pega(T, "$0x12ae4287"));
  for (int i = 0; i < l->q; i++) { long long x; if (inteiro(l->f[i], &x) && (uint32_t)x == h) return 1; }
  return 0;
}
/* tatuagem e linha no inventario andam juntas: so entra a que ele possui, e nenhuma que ele possui sai */
static Pares tatuagens(Save *S, int quem, Pares alvo, Pares atual) {
  Pares v = vazia(alvo.n + atual.n); int fora = 0;
  for (int i = 0; i < alvo.n; i++) if (cat_de(quem, alvo.p[i].a) != I_TATUAGEM || possui(S, quem, hash_de(alvo.p[i].a)) || tem(atual, alvo.p[i])) v.p[v.n++] = alvo.p[i]; else fora++;
  for (int i = 0; i < atual.n; i++) if (cat_de(quem, atual.p[i].a) == I_TATUAGEM && !tem(v, atual.p[i]) && possui(S, quem, hash_de(atual.p[i].a))) v.p[v.n++] = atual.p[i];
  if (fora && !(S->avisos >> quem & 1)) { S->avisos |= 1 << quem; anota("AVISO: %d tatuagem(ns) do padrão %s ainda não tem neste save, ficaram de fora", fora, quem ? "o Jason" : "ela"); }
  int mais = 0; for (int i = 0; i < v.n; i++) mais += cat_de(quem, v.p[i].a) == I_TATUAGEM && !tem(alvo, v.p[i]);
  if (mais && !(S->avisos >> quem & 4)) { S->avisos |= 4 << quem; anota("AVISO: %d tatuagem(ns) a mais que %s já possui foram mantidas", mais, quem ? "o Jason" : "ela"); }
  return v;
}
#define VISUAL 0x3ffu
#define TUDO_LUCIA (VISUAL & ~(1u << I_BARBA | 1u << I_CORBARBA))
static const unsigned EXISTE[2] = {0x7ffffu & ~(1u << I_BARBA | 1u << I_CORBARBA), 0x7ffffu & ~(1u << I_MAQUIAGEM | 1u << I_UNHAS | 1u << I_SALVO)};   /* itens de cada pessoa */
#define QUER(m, i) ((m) >> (i) & 1)
static Pares so_cat(int quem, Pares v, int c) { Pares r = vazia(v.n); for (int i = 0; i < v.n; i++) if (cat_de(quem, v.p[i].a) == c && !tem(r, v.p[i])) r.p[r.n++] = v.p[i]; return r; }
static int iguais(Pares a, Pares b) { if (a.n != b.n) return 0; for (int i = 0; i < a.n; i++) if (!tem(b, a.p[i]) || !tem(a, b.p[i])) return 0; return 1; }
/* troca um item; se ele ja tem as mesmas pecas, nem a ordem muda */
static Pares poe_item(int quem, Pares v, Pares novo, int c) { return iguais(so_cat(quem, v, c), so_cat(quem, novo, c)) ? v : troca_cat(quem, v, novo, c); }
static Pares lucia_alvo(Save *S, Pares at, Pares vis, unsigned m) {
  if ((m & TUDO_LUCIA) == TUDO_LUCIA) return tatuagens(S, 0, vis, at);
  Pares v = at; for (int c = 0; c <= I_PIERCING; c++) if (QUER(m, c)) v = poe_item(0, v, vis, c);
  return QUER(m, I_TATUAGEM) ? tatuagens(S, 0, v, at) : v;
}
static Pares jason_alvo(Save *S, Pares at, const No *PF, unsigned m) {   /* o corpo por ultimo: a posicao dele depende do resto */
  const No *pt = tenta(pega(PF, "jason"), "partes"); Pares v = at;
  for (int c = 0; c <= I_PIERCING; c++) { const No *p = pt && c != I_CORPO && QUER(m, c) ? tenta(pt, ITEM_ID[c]) : NULL; if (p) v = poe_item(1, v, pares_do_perfil(p), c); }
  if (pt && QUER(m, I_TATUAGEM) && tenta(pt, ITEM_ID[I_TATUAGEM])) v = tatuagens(S, 1, v, at);
  return QUER(m, I_CORPO) ? corpo_jason(v, PF) : v;
}
static int verdade(const No *v) { return !(eq(v->s, v->n, "false") || eq(v->s, v->n, "0") || eq(v->s, v->n, "null")); }
static void penteado_fora(Save *S) {
  No *P = item(pega(raiz(S, INV), "$0x789bdd41"), 0), *T = pega(P, "$0xfc8f2620");
  No *a = lista(pega(T, "$0xbe8e255c")), *b = lista(pega(T, "$0x12ae4287")), *c = lista(pega(T, "$0x63b44f39")); int r = -1;
  if (a->q != b->q || a->q != c->q) parei("inventário fora do esperado");
  for (int i = 0; i < a->q; i++) { long long x, y; if (inteiro(a->f[i], &x) && x == 3746064441LL && inteiro(b->f[i], &y) && y == 1746169791LL && verdade(c->f[i])) { if (r >= 0) parei("mais de um penteado equipado"); r = i; } }
  if (r < 0) return;
  int q0 = a->q;
  for (int k = 0; k < T->q; k++) { No *l = lista(T->f[k]); if (l->q != q0) parei("inventário fora do esperado"); memmove(l->f + r, l->f + r + 1, (l->q - 1 - r) * sizeof *l->f); l->q--; }
  No *l = lista(pega(P, "$0xabb1e011")); int w = 0;
  for (int i = 0; i < l->q; i++) {
    long long v = num(l->f[i]);
    if ((v & 15) == 1) { long long q = v >> 4; if (q == r) continue; if (q > r) muda_num(l->f[i], v - 16); }
    l->f[w++] = l->f[i];
  }
  l->q = w; anota("Lucia: penteado da história retirado");
}
#define L1 "0x2750d0b2"
#define L2 "0x3db5f65a"
#define BANHO "0x44a72b72"
static void aparencia(Save *S, const No *PF, const unsigned mk[2]) {
  No *gente = pega(raiz(S, LOOK), "$0x32fe6867"), *e, *r; const No *mod; unsigned m = mk[0];
  if (m & (VISUAL | 1u << I_BANHO | 1u << I_SALVO)) {
    e = pega(por_chave(gente, "0xd058819f"), "$0x05d6ce7c"); const No *M = pega(PF, "mandy");
    mod = copia(item(lista(pega(por_chave(e, L1), ITENS)), 0)); Pares vis = m & VISUAL ? pares_do_perfil(pega(M, "visual")) : vazia(0);
    if (m & VISUAL && !tenta(M, "so") && vis.n < 20) parei("padrão da Lucia incompleto");
    if (m & VISUAL) for (int i = 0; i < 2; i++) { No *l = por_chave(e, i ? L2 : L1); troca(i ? "Lucia: visual 2" : "Lucia: visual 1", l, lucia_alvo(S, pares_do_save(l), vis, m), mod); }
    if (QUER(m, I_BANHO)) troca("Lucia: traje de banho", por_chave(e, BANHO), pares_do_perfil(pega(M, "banho")), mod);
    if (QUER(m, I_SALVO)) {
      r = por_chave(e, "0x880274e1"); No *nome = pega(pega(r, "$0xce95106e"), "$data"); const No *tr = pega(M, "traje_pipework"), *pn = pega(tr, "nome");
      if (!lista(pega(r, ITENS))->q || mesmo_txt(nome, pn)) { troca("Lucia: traje salvo", r, pares_do_perfil(pega(tr, "pecas")), mod); muda_txt(nome, pn); }
      else anota("AVISO: há outro traje salvo no mesmo espaço, deixei como está");
    }
    if (QUER(m, I_CABELO)) penteado_fora(S);
  }
  m = mk[1];
  if (m & (VISUAL | 1u << I_BANHO)) {
    e = pega(por_chave(gente, "0x072b3ff4"), "$0x05d6ce7c"); mod = copia(item(lista(pega(por_chave(e, L1), ITENS)), 0));
    const char *ls[2] = {L1, L2};
    if (m & VISUAL) for (int i = 0; i < 2; i++) { r = por_chave(e, ls[i]); Pares v = pares_do_save(r); if (v.n) troca(i ? "Jason: visual 2" : "Jason: visual 1", r, jason_alvo(S, v, PF, m), mod); }
    if (QUER(m, I_BANHO)) troca("Jason: traje de banho", por_chave(e, BANHO), pares_do_perfil(pega(pega(PF, "jason"), "banho")), mod);
  }
}

/* ---------- estatisticas (linhas do grupo int32) ---------- */
static uint32_t joaat(const char *s) { uint32_t h = 0; for (; *s; s++) { h += (uint8_t)*s; h += h << 10; h ^= h >> 6; } h += h << 3; h ^= h >> 11; return h + (h << 15); }
typedef struct { No *b, *q, *o, *v, *tb, *tq, *to; int mud[64]; long long novo[64]; int n; } Est;
static void est_abre(Est *E, Save *S) {
  No *r = raiz(S, STATS), *g = pega(r, "$0x085ee24c"); memset(E, 0, sizeof *E);
  E->b = lista(pega(g, "$0x92f37a48")); E->q = lista(pega(g, "$0x4d20ff5b")); E->o = lista(pega(g, "$0x46be9d78")); E->v = lista(pega(g, "$0x450ce2f0"));
  if (E->b->q != E->q->q || E->b->q != E->o->q || E->b->q != E->v->q) parei("estatísticas fora do esperado");
  E->tb = lista(pega(r, "$0x50983a95")); E->tq = lista(pega(r, "$0x592f1d24")); E->to = lista(pega(r, "$0xe93457ea"));
}
static int indice(No *t, const char *nome) { uint32_t h = joaat(nome); int a = -1; for (int i = 0; i < t->q; i++) if ((uint32_t)num(t->f[i]) == h) { if (a >= 0) parei("nome repetido nas estatísticas"); a = i; } return a; }
static int linha3(Est *E, int b, int q, int o) { int a = -1; for (int i = 0; i < E->v->q; i++) { long long x; if (inteiro(E->b->f[i], &x) && x == b && num(E->q->f[i]) == q && num(E->o->f[i]) == o) { if (a >= 0) parei("linha repetida nas estatísticas"); a = i; } } return a; }
static int linha(Est *E, const char *b, const char *q, const char *dono) { int i = indice(E->tb, b), j = indice(E->tq, q), k = indice(E->to, dono), l = i < 0 || j < 0 || k < 0 ? -1 : linha3(E, i, j, k); if (l < 0) parei("estatística %s/%s não encontrada", b, q); return l; }
static long long est_val(Est *E, int l) { for (int i = 0; i < E->n; i++) if (E->mud[i] == l) return E->novo[i]; return num(E->v->f[l]); }
static void est_poe(Est *E, int l, long long v) {
  int i = 0; while (i < E->n && E->mud[i] != l) i++;
  if (i == E->n) { if (num(E->v->f[l]) == v) return; if (E->n == 64) parei("mudanças demais"); E->n++; }
  E->mud[i] = l; E->novo[i] = v;
}
static void est_aplica(Est *E) {   /* mantem o total do jogo = Lucia + Jason onde ja era assim */
  int q = E->n;
  for (int i = 0; i < q; i++) {
    int l = E->mud[i]; long long d = num(E->o->f[l]); if (d != 1 && d != 2) continue;
    int b = (int)num(E->b->f[l]), k = (int)num(E->q->f[l]), r0 = linha3(E, b, k, 0), r1 = linha3(E, b, k, 1), r2 = linha3(E, b, k, 2);
    if (r0 < 0 || r1 < 0 || r2 < 0 || num(E->v->f[r0]) != num(E->v->f[r1]) + num(E->v->f[r2])) continue;
    est_poe(E, r0, est_val(E, r1) + est_val(E, r2));
  }
  for (int i = 0; i < E->n; i++) { if (E->novo[i] < 0 || E->novo[i] > 2147483647LL) parei("estatística fora do limite"); muda_num(E->v->f[E->mud[i]], E->novo[i]); }
}
static const char *GENTE[2] = {"lucia", "jason"}, *DONO[2] = {"charlucia", "charjason"}, *NOME[2] = {"Lucia", "Jason"};
static No *conjunto(Save *S, int w) {
  No *l = lista(pega(raiz(S, CHAR_), "$0xdad204f6")); uint32_t h = joaat(GENTE[w]);
  for (int i = 0; i < l->q; i++) { No *n = pega(l->f[i], "$0xacec22be"); if (n->t == '{') n = pega(n, "$data"); if (n->t == '"' && n->n == 10 && (uint32_t)strtoul(n->s + 2, NULL, 16) == h) return l->f[i]; }
  parei("personagem não encontrado"); return NULL;
}
static No *atributos(Save *S, int w) { No *v = lista(pega(conjunto(S, w), "$0x749dbb9e")); if (v->q < 34) parei("atributos fora do esperado"); for (int k = 0; k < v->q; k++) num(v->f[k]); return v; }
/* pontuacao do perfil criminal: texto com 6 casas, de -100 a 10, como o jogo escreve */
static double nota(const No *v) { char b[24], *f; if ((v->t != 'v' && v->t != '"') || v->n < 1 || v->n > 20) parei("perfil criminal fora do esperado"); memcpy(b, v->s, v->n); b[v->n] = 0; if (strspn(b, "-0123456789.") != (size_t)v->n) parei("perfil criminal fora do esperado"); double d = strtod(b, &f); if (*f || d < -100.01 || d > 10.01) parei("perfil criminal fora do limite"); return d; }
static void criminal(Save *S, const No *PF, const unsigned mk[2]) {
  const No *C = tenta(PF, "crime"); if (!C) return;
  for (int w = 0; w < 2; w++) {
    const No *P = QUER(mk[w], I_CRIME) ? tenta(C, GENTE[w]) : NULL; if (!P) continue;
    const No *q = pega(P, "valor"); long long nv = num(pega(P, "nivel")); No *c = conjunto(S, w), *v = pega(c, "$0x177caa16"), *n = pega(c, "$0x5a5b3473");
    double b = nota(q), a = nota(v); if (nv < 0 || nv > 3 || v->t != 'v') parei("perfil criminal fora do esperado");
    if (v->n != q->n || memcmp(v->s, q->s, v->n) || num(n) != nv) { anota("%s: perfil criminal %.1f -> %.1f", NOME[w], a, b); v->s = q->s; v->n = q->n; if (num(n) != nv) muda_num(n, nv); }
  }
}

/* ---------- niveis e barras ---------- */
typedef struct { No *n; long long v; } Muda;
static void contagem(Est *E, const char *a, const char *o, long long v) {
  int u = linha(E, "numlevelups", a, o), d = linha(E, "numleveldowns", a, o); long long x = est_val(E, u), y = est_val(E, d);
  if (x - y == v) return;
  if (x - y < v) est_poe(E, u, v + y); else est_poe(E, d, x - v);
}
static void niveis(Save *S, const No *PF, const unsigned mk[2]) {
  static const char *REC[2] = {"$0x149f1b42", "$0x6e3c5198"}; static const int TOPO[2] = {4, 3}, LM[2][5] = {{40,60,80,90,100},{40,60,80,100,0}}, LP[4] = {40,60,80,100};
  static const char *AT[2] = {"cardio","focus"}, *NV[2] = {"$0x381bd0ae","$0xd3de8c6b"}, *PT[2] = {"$0xbbacaf36","$0x168792d9"}, *RT[2] = {"fôlego","foco"};
  Est E; est_abre(&E, S); Muda m[64]; int q = 0, houve = 0; No *recs = pega(raiz(S, PHYS), "$0x45a134ec");
#define POE(no, val) do { m[q].n = (no); m[q++].v = (val); } while (0)
  for (int w = 0; w < 2; w++) {
    const No *P = tenta(pega(PF, "niveis"), GENTE[w]); if (!P || !(mk[w] & (1u << I_FORCA | 1u << I_PESO | 1u << I_FOLEGO | 1u << I_FOCO))) continue;
    No *R = pega(recs, REC[w]), *at = atributos(S, w), *t; const char *o = DONO[w];
    const No *pq = tenta(P, "weight"); int F = QUER(mk[w], I_FORCA), W = QUER(mk[w], I_PESO) && pq;
    if (F || W) {
    long long sv = F ? num(pega(P, "muscle")) : num(pega(R, "$0x2c4379f2")); if (sv < 0 || sv > TOPO[w]) parei("nível de força do perfil fora do limite");
    No *nv = pega(R, "$0x2c4379f2"), *pt = pega(R, "$0x6d5fdcac"), *pr = pega(R, "$0x98a91935"), *pe = pega(R, "$0x1f03ac22"), *pp = pega(R, "$0x08afad69");
    long long agora = num(nv), peso = num(pe), prog = num(pr), wv = W ? num(pq) : peso < 0 ? 0 : peso > 3 ? 3 : peso;
    if (wv < 0 || wv > 3) parei("peso do perfil fora do limite");
    if (sv >= TOPO[w] && wv) { wv = 0; if (W || peso) anota("AVISO: %s: com a força no máximo, o jogo só aceita o peso no nível 1", NOME[w]); }
    int lm = linha(&E, "currentlevel", "muscle", o), lw = linha(&E, "currentlevel", "weight", o), lu = linha(&E, "numlevelups", "weight", o), ld = linha(&E, "numleveldowns", "weight", o);
    long long sm = est_val(&E, lm), sw = est_val(&E, lw), ups = est_val(&E, lu), dow = est_val(&E, ld), ptv = num(pt), ppv = num(pp);
    if (agora != sv) { POE(nv, sv); if ((t = tenta(R, "$0x9e5680ec")) && num(t)) POE(t, 0); }
    if (F && ptv) POE(pt, 0);
    if (peso != wv) POE(pe, wv);
    if (ppv) POE(pp, 0);
    if (prog != 4 * sv + wv) POE(pr, 4 * sv + wv);
    if (F) est_poe(&E, lm, sv); est_poe(&E, lw, wv); contagem(&E, "weight", o, wv);
    int mm = F && num(at->f[29]) != LM[w][sv], mp = num(at->f[14]) != LP[wv];
    if (mm) POE(at->f[29], LM[w][sv]);
    if (mp) POE(at->f[14], LP[wv]);
    long long pd = prog >= 0 ? prog / 4 : -((-prog + 3) / 4), pm = prog - 4 * pd;
    if (F && (agora != sv || sm != sv || pd != sv || ptv || mm)) { houve = 1; anota("%s: força %lld -> %lld", NOME[w], agora + 1, sv + 1); }
    if (peso != wv || sw != wv || ups - dow != wv || ppv || pm != wv || mp) { houve = 1; anota("%s: peso %lld -> %lld", NOME[w], peso + 1, wv + 1); }
    }
    for (int k = 0; k < 2; k++) {
      if (!QUER(mk[w], k ? I_FOCO : I_FOLEGO)) continue;
      long long v = num(pega(P, AT[k])); if (v < 0 || v > 3) parei("nível do perfil fora do limite");
      No *n = pega(R, NV[k]), *p = pega(R, PT[k]); int l = linha(&E, "currentlevel", AT[k], o); long long x = num(n), s = est_val(&E, l), pv = num(p);
      if (x != v) { POE(n, v); if (!k && (t = tenta(R, "$0x62d12a89")) && num(t)) POE(t, 0); if (pv) POE(p, 0); }
      est_poe(&E, l, v); contagem(&E, AT[k], o, v);
      if (x != v || s != v) { houve = 1; anota("%s: %s %lld -> %lld", NOME[w], RT[k], x + 1, v + 1); }
    }
  }
  if (!houve) return;
  for (int i = 0; i < q; i++) muda_num(m[i].n, m[i].v);
  est_aplica(&E);
}
static void barras(Save *S, const No *PF, const unsigned mk[2]) {
  static const char *CP[4] = {"healthmax","staminamax","meleestaminamax","specialabilitymax"}, *RT[4] = {"saúde","fôlego máx","luta máx","foco máx"};
  Est E; est_abre(&E, S); Muda m[16]; int q = 0, houve = 0;
  for (int w = 0; w < 2; w++) {
    const No *P = tenta(pega(PF, "barras"), GENTE[w]); if (!P) continue; No *at = atributos(S, w);
    for (int c = 0; c < 4; c++) {
      static const int BI[4] = {I_SAUDE, I_FOLEGO, I_LUTA, I_FOCO};
      const No *x = tenta(P, CP[c]); if (!x || !QUER(mk[w], BI[c])) continue; long long v = num(x); if (v < 0 || v > 100) parei("barra do perfil fora do limite");
      int lp = linha(&E, "points", CP[c], DONO[w]), lr = linha(&E, "rank", CP[c], DONO[w]); long long a = num(at->f[c]), b = num(at->f[c + 30]);
      if (a != v || b != v || est_val(&E, lp) != v || est_val(&E, lr) != v) { houve = 1; anota("%s: %s %lld -> %lld", NOME[w], RT[c], a, v); }
      if (a != v) POE(at->f[c], v);
      if (b != v) POE(at->f[c + 30], v);
      est_poe(&E, lp, v); est_poe(&E, lr, v);
    }
  }
  if (!houve) return;
  for (int i = 0; i < q; i++) muda_num(m[i].n, m[i].v);
  est_aplica(&E);
}
static void relacionamento(Save *S, const No *PF) {
  No *R = raiz(S, CHAR_); const No *q = pega(PF, "relacionamento"); long long alvo = num(pega(q, "valor")), nv = num(pega(q, "nivel"));
  No *v = pega(R, "$0xab1347a3"), *n = pega(R, "$0x650b110b"); long long teto = num(pega(R, "$0x41319109"));
  if (alvo < 0 || alvo > 100 || nv < 0 || nv > 3) parei("relacionamento do perfil fora do limite");
  if (teto < alvo || verdade(pega(R, "$0xa166f47a")) || verdade(pega(R, "$0x5a51aa09"))) { anota("AVISO: a história está limitando o relacionamento, não mexi"); return; }
  if (num(v) != alvo || num(n) != nv) { anota("Relacionamento: %lld -> %lld", num(v), alvo); muda_num(v, alvo); muda_num(n, nv); }
}

/* ---------- montar e conferir ---------- */
static int monta(Save *S, uint8_t **pj, size_t *pn) {
  Txt n[NB]; int mud = 0; size_t tam = S->n + 64;
  for (int b = 0; b < NB; b++) { memset(&n[b], 0, sizeof n[b]); escreve_no(&n[b], S->d[b]); mud += n[b].n != S->orig[b].n || memcmp(n[b].p, S->orig[b].p, n[b].n); tam += n[b].n; }
  if (!mud) return 0;
  uint8_t *o = aloca(tam); size_t u = 0, pos = 0;
  for (int i = 0; i < S->q; i++) {
    Ent *e = S->e + i; memcpy(o + u, S->j + pos, e->off - pos); u += e->off - pos; pos = (size_t)e->off + e->sz;
    const char *p = (const char *)S->j + e->off; size_t z = e->sz;
    for (int b = 0; b < NB; b++) if (S->i[b] == i) { p = n[b].p; z = n[b].n; }
    w32(o + 16 + 20 * i + 12, (uint32_t)u); w32(o + 16 + 20 * i + 16, (uint32_t)z);
    memcpy(o + u, p, z); u += z;
  }
  size_t fim = S->n; while (fim > pos && !S->j[fim - 1]) fim--;
  memcpy(o + u, S->j + pos, fim - pos); u += fim - pos;
  u += 2 + (16 - (u + 2) % 16) % 16;                   /* zeros do fim, como o jogo escreve (aloca ja zera) */
  while (u < S->n) u += 16;
  if (u > tam) parei("tamanho inesperado"); *pj = o; *pn = u; return 1;
}
static unsigned tem_padrao(const No *PF, int w) {   /* itens que a pessoa ja guardou */
  const No *P = pega(PF, w ? "jason" : "mandy"), *pt = tenta(P, "partes"), *n = tenta(pega(PF, "niveis"), GENTE[w]), *b = tenta(pega(PF, "barras"), GENTE[w]), *C = tenta(PF, "crime"); unsigned m = 0;
#define TEM(i, x) do { if (x) m |= 1u << (i); } while (0)
  for (int c = 0; c <= I_PIERCING; c++) TEM(c, w ? c == I_CORPO ? tenta(P, "corpo") != NULL : tenta(pt, ITEM_ID[c]) != NULL : tem_visual(P, c));
  TEM(I_BANHO, tenta(P, "banho")); TEM(I_SALVO, tenta(P, "traje_pipework")); TEM(I_FORCA, tenta(n, "muscle")); TEM(I_PESO, tenta(n, "weight"));
  TEM(I_FOLEGO, tenta(n, "cardio") && tenta(b, "staminamax")); TEM(I_FOCO, tenta(n, "focus") && tenta(b, "specialabilitymax"));
  TEM(I_SAUDE, tenta(b, "healthmax")); TEM(I_LUTA, tenta(b, "meleestaminamax")); TEM(I_CRIME, tenta(C, GENTE[w])); return m & EXISTE[w];
}
static void aplica(Save *S, const No *PF, const unsigned mk[3]) {
  unsigned m[3] = {mk[0] & tem_padrao(PF, 0), mk[1] & tem_padrao(PF, 1), mk[2] && tenta(PF, "relacionamento")}; if (!m[0] && !m[1] && !m[2]) parei("nada do que foi marcado tem um padrão guardado");
  tabelas(PF); aparencia(S, PF, m); niveis(S, PF, m); barras(S, PF, m); criminal(S, PF, m); if (m[2]) relacionamento(S, PF); }
int restaurar(const uint8_t *raw, size_t rnn, const char *perfil, size_t pn, const unsigned marca[3], uint64_t agora, Bytes *out, char *resumo, size_t rn) {
  static Bytes j, k; static uint8_t *b; char lixo[2048] = ""; j.p = k.p = NULL; out->p = NULL; out->n = 0; resumo[0] = 0; g_res = resumo; g_rn = rn;
  if (setjmp(g_pulo)) { free(j.p); free(k.p); free(out->p); out->p = NULL; libera_tudo(); return -1; }
  if (asav_dec(raw, rnn, &j)) longjmp(g_pulo, 1);
  No *PF = le_tudo(perfil, pn); Save S, V, Z; size_t bn = 0; int r;
  abre(&S, j.p, j.n); aplica(&S, PF, marca); r = monta(&S, &b, &bn);
  if (r) {
    if (asav_enc(b, bn, raw, agora, out)) longjmp(g_pulo, 1);
    if (asav_dec(out->p, out->n, &k)) longjmp(g_pulo, 1);      /* reabre o que gerou e confere */
    if (k.n != bn || memcmp(k.p, b, bn)) parei("conferência: o arquivo gerado não volta igual");
    abre(&V, k.p, k.n); if (V.q != S.q) parei("conferência: blocos diferentes");
    for (int i = 0; i < S.q; i++) {
      int nosso = 0; for (int c = 0; c < NB; c++) nosso |= S.i[c] == i;
      if (V.e[i].h != S.e[i].h || V.e[i].x != S.e[i].x || V.e[i].y != S.e[i].y || (!nosso && (V.e[i].sz != S.e[i].sz || memcmp(k.p + V.e[i].off, j.p + S.e[i].off, S.e[i].sz)))) parei("conferência: mudou um bloco que não podia");
    }
    uint8_t *x; size_t xn; Z = V; g_res = lixo; g_rn = sizeof lixo; aplica(&Z, PF, marca); if (monta(&Z, &x, &xn)) parei("conferência: a restauração não ficou estável");
  }
  free(j.p); free(k.p); libera_tudo(); return r;
}


/* ---------- leitura dos itens do save ---------- */
static const char *PESSOA[2] = {"0xd058819f", "0x072b3ff4"}, *QUEM[2] = {"Lucia", "Jason"};
static const char *REG[2] = {"$0x149f1b42", "$0x6e3c5198"}, *NIVEL[4] = {"$0x2c4379f2","$0x381bd0ae","$0xd3de8c6b","$0x1f03ac22"}, *NIV[4] = {"muscle","cardio","focus","weight"};
static const char *BARRA[4] = {"healthmax","staminamax","meleestaminamax","specialabilitymax"};
static No *registro(Save *S, int quem, const char *k) { return por_chave(pega(por_chave(pega(raiz(S, LOOK), "$0x32fe6867"), PESSOA[quem]), "$0x05d6ce7c"), k); }
static No *ficha(Save *S, int quem) { return pega(pega(raiz(S, PHYS), "$0x45a134ec"), REG[quem]); }
static No *novo_no(char t) { No *l = aloca(sizeof *l); l->t = t; return l; }
static No *para_lista(Pares v) { No *l = novo_no('['); for (int i = 0; i < v.n; i++) { No *p = novo_no('['); poe(p, NULL, 0, copia(v.p[i].a)); poe(p, NULL, 0, copia(v.p[i].b)); poe(l, NULL, 0, p); } return l; }
static void poe_chave(No *o, const char *k, No *v) { for (int i = 0; i < o->q; i++) if (eq(o->k[i], o->kn[i], k)) { o->f[i] = v; return; } poe(o, k, (int)strlen(k), v); }
static int tem_hash(Pares v, uint32_t h) { for (int i = 0; i < v.n; i++) if (hash_de(v.p[i].a) == h) return 1; return 0; }
static Pares visual_do_save(Save *S, int quem) {
  Pares v = pares_do_save(registro(S, quem, L2));
  if (!quem && tem_hash(v, 0x2d338191)) { Pares r = vazia(v.n); for (int i = 0; i < v.n; i++) if (hash_de(v.p[i].a) != 0x5ba5864b) r.p[r.n++] = v.p[i]; v = r; } /* pes da Lucia junto dos da Mandy */
  return v;
}
static void sai_txt(Txt *t, const char *s) { sai(t, s, strlen(s)); }
static void sai_num(Txt *t, long long v) { char b[24]; snprintf(b, sizeof b, "%lld", v); sai_txt(t, b); }
static void sai_item(Txt *t, int i) { if (t->p[t->n - 1] != '{') sai_txt(t, ","); sai_txt(t, "\""); sai_txt(t, ITEM_ID[i]); sai_txt(t, "\":"); }
static void sai_pecas(Txt *t, int i, Pares v) {   /* "hash" ou "hash:variante" */
  sai_item(t, i); sai_txt(t, "[");
  for (int k = 0; k < v.n; k++) { hash_de(v.p[k].a); hash_de(v.p[k].b); if (k) sai_txt(t, ","); sai_txt(t, "\""); sai(t, v.p[k].a->s + 2, 8); if (!eq(v.p[k].b->s, 10, "0x44e21c90")) { sai_txt(t, ":"); sai(t, v.p[k].b->s + 2, 8); } sai_txt(t, "\""); }
  sai_txt(t, "]");
}
static void sai_dupla(Txt *t, int i, long long a, long long b) { sai_item(t, i); sai_txt(t, "["); sai_num(t, a); sai_txt(t, ","); sai_num(t, b); sai_txt(t, "]"); }
static void sai_um(Txt *t, int i, long long a) { sai_item(t, i); sai_num(t, a); }
static void sai_crime(Txt *t, const No *v, const No *n) { nota(v); sai_item(t, I_CRIME); sai_txt(t, "["); sai(t, v->s, v->n); sai_txt(t, ","); sai_num(t, num(n)); sai_txt(t, "]"); }
static int fecha_txt(Txt *t, Bytes *out) { out->p = malloc(t->n + 1); if (!out->p) parei("sem memória"); memcpy(out->p, t->p, t->n); out->p[t->n] = 0; out->n = t->n; return 0; }
int padrao(const char *perfil, size_t pn, Bytes *out) {
  out->p = NULL; out->n = 0; if (setjmp(g_pulo)) { libera_tudo(); return -1; }
  No *PF = le_tudo(perfil, pn); tabelas(PF); Txt t = {0}; sai_txt(&t, "{");
  for (int w = 0; w < 2; w++) {
    sai_txt(&t, w ? ",\"jason\":{" : "\"lucia\":{"); const No *P = pega(PF, w ? "jason" : "mandy"), *pt = w ? tenta(P, "partes") : NULL;
    unsigned tm = tem_padrao(PF, w);
    if (w) { if (QUER(tm, I_CORPO)) sai_pecas(&t, I_CORPO, pares_do_perfil(pega(P, "corpo"))); for (int c = 0; pt && c <= I_PIERCING; c++) if (c != I_CORPO && tenta(pt, ITEM_ID[c])) sai_pecas(&t, c, pares_do_perfil(tenta(pt, ITEM_ID[c]))); }
    else if (tenta(P, "visual")) { Pares v = pares_do_perfil(pega(P, "visual")); for (int c = 0; c <= I_PIERCING; c++) if (QUER(tm, c)) sai_pecas(&t, c, so_cat(0, v, c)); }
    if (QUER(tm, I_BANHO)) sai_pecas(&t, I_BANHO, pares_do_perfil(pega(P, "banho")));
    if (QUER(tm, I_SALVO)) sai_pecas(&t, I_SALVO, pares_do_perfil(pega(pega(P, "traje_pipework"), "pecas")));
    const No *n = pega(pega(PF, "niveis"), GENTE[w]), *b = pega(pega(PF, "barras"), GENTE[w]);
    if (QUER(tm, I_FORCA)) sai_um(&t, I_FORCA, num(pega(n, NIV[0])) + 1);
    if (QUER(tm, I_FOLEGO)) sai_dupla(&t, I_FOLEGO, num(pega(n, NIV[1])) + 1, num(pega(b, BARRA[1])));
    if (QUER(tm, I_FOCO)) sai_dupla(&t, I_FOCO, num(pega(n, NIV[2])) + 1, num(pega(b, BARRA[3])));
    if (QUER(tm, I_SAUDE)) sai_um(&t, I_SAUDE, num(pega(b, BARRA[0])));
    if (QUER(tm, I_LUTA)) sai_um(&t, I_LUTA, num(pega(b, BARRA[2])));
    if (tenta(n, NIV[3])) sai_um(&t, I_PESO, num(tenta(n, NIV[3])) + 1);
    const No *cr = tenta(PF, "crime"); cr = cr ? tenta(cr, GENTE[w]) : NULL; if (cr) sai_crime(&t, pega(cr, "valor"), pega(cr, "nivel")); sai_txt(&t, "}");
  }
  sai_txt(&t, ",\"dois\":{"); const No *rl = tenta(PF, "relacionamento"); if (rl) sai_dupla(&t, I_REL, num(pega(rl, "valor")), num(pega(rl, "nivel"))); sai_txt(&t, "}}");
  int r = fecha_txt(&t, out); libera_tudo(); return r;
}
static void progresso(Save *S, char *o, size_t n) {   /* totalprogressmade: "" se nao achar */
  o[0] = 0; No *r = raiz(S, STATS), *tq = lista(pega(r, "$0x592f1d24")); int k = indice(lista(pega(r, "$0x50983a95")), "totalprogressmade"), z0 = -1; if (k < 0) return;
  for (int i = 0; i < tq->q && z0 < 0; i++) if (!num(tq->f[i])) z0 = i;   /* linha sem qualificador = o total */
  for (int g = 0; g < r->q; g++) {
    No *b = tenta(r->f[g], "$0x92f37a48"), *c = tenta(r->f[g], "$0x4d20ff5b"), *v = tenta(r->f[g], "$0x450ce2f0"); if (!b || !c || !v) continue; b = lista(b); c = lista(c); v = lista(v);
    for (int i = 0; i < b->q && i < c->q && i < v->q; i++) { long long x, y; if (inteiro(b->f[i], &x) && x == k && inteiro(c->f[i], &y) && y == z0 && v->f[i]->t == 'v' && v->f[i]->n < 24) { char z[24]; memcpy(z, v->f[i]->s, v->f[i]->n); z[v->f[i]->n] = 0; double d = strtod(z, NULL); if (d >= 0 && d <= 100) snprintf(o, n, "%.1f", d); return; } }
  }
}
int estado(const uint8_t *raw, size_t rnn, const char *perfil, size_t pn, Bytes *out) {
  static Bytes j; j.p = NULL; out->p = NULL; out->n = 0; if (setjmp(g_pulo)) { free(j.p); libera_tudo(); return -1; }
  if (asav_dec(raw, rnn, &j)) longjmp(g_pulo, 1);
  No *PF = le_tudo(perfil, pn); tabelas(PF); Save S; abre(&S, j.p, j.n); Txt t = {0}; char pct[32];
  sai_txt(&t, "{\"t\":"); sai_num(&t, (long long)u64(raw + 0x20)); progresso(&S, pct, sizeof pct); sai_txt(&t, ",\"pct\":"); sai_txt(&t, *pct ? pct : "null"); sai_txt(&t, ",\"nome\":\"");
  for (int i = 0x28; i + 1 < 0x160; i += 2) { unsigned c = raw[i] | raw[i + 1] << 8; char b[8]; if (!c) break; snprintf(b, sizeof b, "\\u%04x", c); sai_txt(&t, b); }
  sai_txt(&t, "\"");
  for (int w = 0; w < 2; w++) {
    sai_txt(&t, w ? ",\"jason\":{" : ",\"lucia\":{"); Pares v = visual_do_save(&S, w);
    for (int c = 0; c <= I_PIERCING; c++) if (w ? c != I_MAQUIAGEM && c != I_UNHAS : (int)QUER(TUDO_LUCIA, c)) sai_pecas(&t, c, so_cat(w, v, c));
    sai_pecas(&t, I_BANHO, pares_do_save(registro(&S, w, BANHO))); if (!w) sai_pecas(&t, I_SALVO, pares_do_save(registro(&S, 0, "0x880274e1")));
    No *f = ficha(&S, w), *at = atributos(&S, w);
    sai_um(&t, I_FORCA, num(pega(f, NIVEL[0])) + 1); sai_dupla(&t, I_FOLEGO, num(pega(f, NIVEL[1])) + 1, num(at->f[1])); sai_dupla(&t, I_FOCO, num(pega(f, NIVEL[2])) + 1, num(at->f[3]));
    sai_um(&t, I_SAUDE, num(at->f[0])); sai_um(&t, I_LUTA, num(at->f[2])); sai_um(&t, I_PESO, num(pega(f, NIVEL[3])) + 1); No *cj = conjunto(&S, w); sai_crime(&t, pega(cj, "$0x177caa16"), pega(cj, "$0x5a5b3473")); sai_txt(&t, "}");
  }
  sai_txt(&t, ",\"dois\":{"); sai_dupla(&t, I_REL, num(pega(raiz(&S, CHAR_), "$0xab1347a3")), num(pega(raiz(&S, CHAR_), "$0x650b110b"))); sai_txt(&t, "}}");
  int r = fecha_txt(&t, out); free(j.p); libera_tudo(); return r;
}

/* ---------- guardar itens do save como padrao ---------- */
static int g_mudou;
static void poe_valor(No *o, const char *k, long long v, long long max, int w, int it) { if (v < 0 || v > max) parei("%s: %s fora do esperado neste save, não guardei nada", QUEM[w], ITEM_NOME[it]); No *a = tenta(o, k); if (!a) { a = novo_no('v'); muda_num(a, -1); poe_chave(o, k, a); } if (num(a) != v) { muda_num(a, v); g_mudou = 1; } }
int guardar(const uint8_t *raw, size_t rnn, const char *perfil, size_t pn, const unsigned marca[3], const char *data, Bytes *out, char *resumo, size_t rn) {
  static Bytes j; j.p = NULL; out->p = NULL; out->n = 0; resumo[0] = 0; g_res = resumo; g_rn = rn; g_mudou = 0;
  if (setjmp(g_pulo)) { free(j.p); free(out->p); out->p = NULL; libera_tudo(); return -1; }
  if (!marca[0] && !marca[1] && !marca[2]) parei("nada marcado");
  if (asav_dec(raw, rnn, &j)) longjmp(g_pulo, 1);
  No *PF = le_tudo(perfil, pn); tabelas(PF); Save S; abre(&S, j.p, j.n);
  for (int w = 0; w < 2; w++) {
    unsigned m = marca[w] & EXISTE[w]; if (!m) continue; No *P = pega(PF, w ? "jason" : "mandy");
    if (m & VISUAL) {
      Pares at = visual_do_save(&S, w), v = {0}; No *pt = NULL;
      if (at.n < 30 || at.n > 250) parei("%s: o visual deste save está incompleto, não guardei nada", QUEM[w]);
      if (w) { pt = tenta(P, "partes"); if (!pt) { pt = novo_no('{'); poe_chave(P, "partes", pt); } } else if (tenta(P, "visual")) v = pares_do_perfil(pega(P, "visual")); else { v = vazia(0); if (!tenta(P, "so")) poe_chave(P, "so", novo_no('{')); }
      for (int c = 0; c <= I_PIERCING; c++) {
        if (!QUER(m, c)) continue;
        Pares novo = so_cat(w, at, c), velho; No *ant = !w ? NULL : c == I_CORPO ? tenta(P, "corpo") : tenta(pt, ITEM_ID[c]); int falta = w ? !ant : !tem_visual(P, c);
        velho = w ? ant ? pares_do_perfil(ant) : vazia(0) : so_cat(0, v, c);
        if ((c == I_CORPO && novo.n < 3) || ((c == I_ROSTO || c == I_CABELO || c == I_COR) && !novo.n)) parei("%s: não achei %s neste save, não guardei nada", QUEM[w], ITEM_NOME[c]);
        if (iguais(novo, velho) && !falta) continue;
        g_mudou = 1; if (c == I_CORPO && tenta(P, "controles")) poe_chave(P, "controles", novo_no('{'));   /* so informativo, ficaria velho */
        if (!w) { v = troca_cat(0, v, at, c); if (tenta(P, "so")) { No *u = novo_no('v'); muda_num(u, 1); poe_chave(tenta(P, "so"), ITEM_ID[c], u); } } else if (c == I_CORPO) poe_chave(P, "corpo", para_lista(novo)); else poe_chave(pt, ITEM_ID[c], para_lista(novo));
      }
      if (!w) poe_chave(P, "visual", para_lista(v));
    }
    if (QUER(m, I_BANHO)) { Pares n = pares_do_save(registro(&S, w, BANHO)); if (!tenta(P, "banho") || !iguais(n, pares_do_perfil(pega(P, "banho")))) { poe_chave(P, "banho", para_lista(n)); g_mudou = 1; } }
    if (!w && QUER(m, I_SALVO)) {
      No *r = registro(&S, 0, "0x880274e1"), *T = tenta(P, "traje_pipework"); Pares n = pares_do_save(r); if (!n.n) parei("não há traje salvo neste save, não guardei nada");
      No *nome = pega(pega(r, "$0xce95106e"), "$data");
      if (!T) { T = novo_no('{'); poe_chave(T, "pecas", novo_no('[')); No *z = novo_no('"'); z->s = ""; poe_chave(T, "nome", z); poe_chave(P, "traje_pipework", T); }
      if (!iguais(n, pares_do_perfil(pega(T, "pecas"))) || !mesmo_txt(nome, pega(T, "nome"))) { poe_chave(T, "pecas", para_lista(n)); muda_txt(pega(T, "nome"), nome); g_mudou = 1; }
    }
    No *f = ficha(&S, w), *at = atributos(&S, w), *n = pega(pega(PF, "niveis"), GENTE[w]), *b = pega(pega(PF, "barras"), GENTE[w]);
    if (QUER(m, I_FORCA)) poe_valor(n, NIV[0], num(pega(f, NIVEL[0])), w ? 3 : 4, w, I_FORCA);
    if (QUER(m, I_FOLEGO)) { poe_valor(n, NIV[1], num(pega(f, NIVEL[1])), 3, w, I_FOLEGO); poe_valor(b, BARRA[1], num(at->f[1]), 100, w, I_FOLEGO); }
    if (QUER(m, I_FOCO)) { poe_valor(n, NIV[2], num(pega(f, NIVEL[2])), 3, w, I_FOCO); poe_valor(b, BARRA[3], num(at->f[3]), 100, w, I_FOCO); }
    if (QUER(m, I_SAUDE)) poe_valor(b, BARRA[0], num(at->f[0]), 100, w, I_SAUDE);
    if (QUER(m, I_LUTA)) poe_valor(b, BARRA[2], num(at->f[2]), 100, w, I_LUTA);
    if (QUER(m, I_PESO)) { poe_valor(n, NIV[3], num(pega(f, NIVEL[3])), 3, w, I_PESO); }
    if (QUER(m, I_CRIME)) {
      No *cj = conjunto(&S, w), *v = pega(cj, "$0x177caa16"), *l = pega(cj, "$0x5a5b3473"), *C = tenta(PF, "crime"), *q; nota(v); long long nv = num(l); if (nv < 0 || nv > 3) parei("%s: perfil criminal fora do esperado neste save, não guardei nada", QUEM[w]);
      if (!C) { C = novo_no('{'); poe_chave(PF, "crime", C); }
      q = tenta(C, GENTE[w]); if (!q || pega(q, "valor")->n != v->n || memcmp(pega(q, "valor")->s, v->s, v->n) || num(pega(q, "nivel")) != nv) {
        No *x = novo_no('"'), *y = novo_no('v'); x->s = v->s; x->n = v->n; muda_num(y, nv); q = novo_no('{'); poe_chave(q, "valor", x); poe_chave(q, "nivel", y); poe_chave(C, GENTE[w], q); g_mudou = 1; }
    }
  }
  if (marca[2]) { No *C = raiz(&S, CHAR_), *q = tenta(PF, "relacionamento"); if (!q) { q = novo_no('{'); poe_chave(PF, "relacionamento", q); } poe_valor(q, "valor", num(pega(C, "$0xab1347a3")), 100, 0, I_REL); poe_valor(q, "nivel", num(pega(C, "$0x650b110b")), 3, 0, I_REL); }
  int mudou = g_mudou;
  if (mudou) {
    No *d = tenta(PF, "atualizado"); if (d && d->t == '"') { d->s = data; d->n = (int)strlen(data); }
    Txt t = {0}; escreve_no(&t, PF); le_tudo(t.p, t.n); fecha_txt(&t, out);
  }
  free(j.p); libera_tudo(); return mudou;
}
