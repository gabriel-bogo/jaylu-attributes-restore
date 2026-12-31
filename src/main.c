/* JayLu Attributes Restore: restaura e guarda o visual do save pelo Garlic SaveMgr que ja roda no console. GNU GPL v3. */
#include "nucleo.h"
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#ifdef __PROSPERO__
#include <sys/types.h>
#include <sys/sysctl.h>
#include <ifaddrs.h>
#endif
#ifndef PASTA
#define PASTA "/data/visual-gta"
#endif
#ifndef PORTA_GARLIC
#define PORTA_GARLIC 8082
#endif
#ifndef PORTA
#define PORTA 8095
#endif
#ifndef ESPERA
#define ESPERA 25
#endif
#define VERSAO "3.2"
/* edicoes do jogo; so a primeira foi testada num console */
static const char *const TITULOS[] = {"PPSA01547", "PPSA38500", "PPSA29660"};
#define ULTIMO 99                 /* maior numero de slot aceito */
static char g_uid[9], g_nome[40], DIRU[200], ARQP[240], ARQA[260];   /* usuario ativo, pasta, padrao e padrao anterior */
static const char *g_titulo = "PPSA01547"; static int g_slot = -1; static char SAVE[200], ARQ[16];
static void usa_slot(int n) {
  g_slot = n; snprintf(ARQ, sizeof ARQ, "SARC%04d", n); snprintf(SAVE, sizeof SAVE, "/user/home/%s/savedata_prospero/%s/sdimg_SAVEDATA%s", g_uid, g_titulo, ARQ);
}
static const char *onde(void) { static char b[24]; snprintf(b, sizeof b, "slot %d", g_slot); return b; }
extern const char perfil_ini[], perfil_fim[], pagina_ini[], pagina_fim[];
static char g_txt[3072];

/* ---------- avisos e registro ---------- */
typedef struct { char a[45]; char m[3075]; } Aviso;
#ifdef __PROSPERO__
int sceKernelSendNotificationRequest(int, Aviso *, size_t, int);
int sceUserServiceInitialize(void *);
int sceUserServiceGetForegroundUser(int *);
#endif
static void registra(const char *s) {
  time_t t = time(NULL); struct tm m; localtime_r(&t, &m); FILE *f = fopen(PASTA "/registro.txt", "a"); if (!f) return;
  fprintf(f, "%04d-%02d-%02d %02d:%02d:%02d %s\n", m.tm_year + 1900, m.tm_mon + 1, m.tm_mday, m.tm_hour, m.tm_min, m.tm_sec, s); fclose(f);
}
static void avisa(const char *f, ...) {
  static Aviso q; memset(&q, 0, sizeof q); va_list a; va_start(a, f); vsnprintf(q.m, 900, f, a); va_end(a); registra(q.m);
#ifdef __PROSPERO__
  char *l = strchr(q.m, '\n'); if (l) *l = 0;   /* na TV so a primeira linha; o registro fica com tudo */
  sceKernelSendNotificationRequest(0, &q, sizeof q, 0);
#else
  printf("[aviso] %s\n", q.m);
#endif
}
static int erro(const char *f, ...) { va_list a; va_start(a, f); vsnprintf(g_txt, sizeof g_txt, f, a); va_end(a); return -1; }

/* ---------- arquivos ---------- */
static int le_arq(const char *c, Bytes *b) {
  b->p = NULL; b->n = 0; int f = open(c, O_RDONLY); if (f < 0) return -1; struct stat s;
  if (fstat(f, &s) || s.st_size < 0 || s.st_size > (64 << 20) || !(b->p = malloc(s.st_size + 1))) { close(f); return -1; }
  while (b->n < (size_t)s.st_size) { ssize_t r = read(f, b->p + b->n, s.st_size - b->n); if (r <= 0) break; b->n += r; }
  close(f); b->p[b->n] = 0; if (b->n != (size_t)s.st_size) { free(b->p); b->p = NULL; return -1; } return 0;
}
static int igual_arq(const char *c, const void *p, size_t n) { Bytes b; if (le_arq(c, &b)) return 0; int r = b.n == n && !memcmp(b.p, p, n); free(b.p); return r; }
static int grava(const char *c, const void *p, size_t n) {   /* grava ao lado, confere e so entao poe no lugar */
  char t[300]; snprintf(t, sizeof t, "%s.novo", c); int f = open(t, O_WRONLY | O_CREAT | O_TRUNC, 0666); if (f < 0) return -1; size_t u = 0;
  while (u < n) { ssize_t r = write(f, (const char *)p + u, n - u); if (r <= 0) break; u += r; }
  fsync(f); if (close(f) || u != n || !igual_arq(t, p, n)) return -1;
  return rename(t, c) || !igual_arq(c, p, n) ? -1 : 0;
}
/* quem esta usando o PS5 agora: so os saves dessa pessoa existem para o payload */
static int usuario(void) {
  char id[9] = "", nome[40] = "", c[100]; Bytes b;
#ifdef __PROSPERO__
  int u = 0; if (sceUserServiceGetForegroundUser(&u) || u <= 0) return erro("Não consegui saber quem está usando o PS5. Entre com o seu usuário e tente de novo.");
  snprintf(id, sizeof id, "%08x", (unsigned)u); snprintf(c, sizeof c, "/user/home/%s/username.dat", id);
#else
  if (le_arq(PASTA "/USUARIO", &b)) return erro("Não consegui saber quem está usando o PS5. Entre com o seu usuário e tente de novo."); snprintf(id, sizeof id, "%.8s", (char *)b.p); free(b.p); snprintf(c, sizeof c, PASTA "/NOME_%s", id);
#endif
  if (!le_arq(c, &b)) { snprintf(nome, sizeof nome, "%.16s", (char *)b.p); free(b.p); }
  for (char *p = nome; *p; p++) if ((unsigned char)*p < 32 || *p == '"' || *p == '\\') *p = '_';
  if (!*nome) snprintf(nome, sizeof nome, "Usuário %s", id);
  g_titulo = TITULOS[0]; for (size_t i = 0; i < sizeof TITULOS / sizeof *TITULOS; i++) { snprintf(c, sizeof c, "/user/home/%s/savedata_prospero/%s", id, TITULOS[i]); if (!access(c, F_OK)) { g_titulo = TITULOS[i]; break; } }
  strcpy(g_uid, id); strcpy(g_nome, nome); snprintf(DIRU, sizeof DIRU, PASTA "/usuarios/%s", id); snprintf(ARQP, sizeof ARQP, "%s/perfil.json", DIRU); snprintf(ARQA, sizeof ARQA, "%s/perfil-anterior.json", DIRU);
  return 0;
}
static int perfil(Bytes *b) {   /* um padrao por usuario */
  if (!le_arq(ARQP, b) && b->n) return 0;
  free(b->p); b->p = NULL; if (access(ARQP, F_OK) == 0) return erro("Não consegui ler o padrão guardado.");
  char c[240]; mkdir(PASTA "/usuarios", 0777); mkdir(DIRU, 0777); snprintf(c, sizeof c, "%s/backups", DIRU); mkdir(c, 0777);
  if (grava(ARQP, perfil_ini, perfil_fim - perfil_ini)) return erro("Não consegui criar o padrão em %s.", DIRU);
  return le_arq(ARQP, b) ? erro("Não consegui ler o padrão.") : 0;
}
static void hora(char *b, size_t n) { time_t t = time(NULL); struct tm m; localtime_r(&t, &m); snprintf(b, n, "%04d-%02d-%02d_%02dh%02dm%02d", m.tm_year + 1900, m.tm_mon + 1, m.tm_mday, m.tm_hour, m.tm_min, m.tm_sec); }

/* ---------- conversa com o Garlic ---------- */
static int manda(int s, const void *p, size_t n) { size_t u = 0; while (u < n) { ssize_t r = send(s, (const char *)p + u, n - u, 0); if (r < 0 && errno == EINTR) continue; if (r <= 0) return -1; u += r; } return 0; }
static int garlic(const char *met, const char *url, const void *corpo, size_t cn, Bytes *b) {
  b->p = NULL; b->n = 0; int s = socket(AF_INET, SOCK_STREAM, 0); if (s < 0) return -1;
  struct timeval t = {60, 0}; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t); setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &t, sizeof t);
  struct sockaddr_in a; memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons(PORTA_GARLIC); a.sin_addr.s_addr = htonl(0x7f000001);
  char h[512]; int k = snprintf(h, sizeof h, "%s %s HTTP/1.1\r\nHost: 127.0.0.1:%d\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n", met, url, PORTA_GARLIC, cn);
  if (connect(s, (struct sockaddr *)&a, sizeof a) || manda(s, h, k) || (cn && manda(s, corpo, cn))) { close(s); return -1; }
  size_t cap = 1 << 20, u = 0; uint8_t *p = malloc(cap + 1); if (!p) { close(s); return -1; }
  for (;;) {
    if (u == cap) { if (cap >= (64u << 20)) break; uint8_t *q = realloc(p, cap * 2 + 1); if (!q) break; p = q; cap *= 2; }
    ssize_t r = recv(s, p + u, cap - u, 0); if (r < 0 && errno == EINTR) continue; if (r <= 0) { if (r < 0) u = 0; break; } u += r;
  }
  close(s); p[u] = 0; char *f = u ? strstr((char *)p, "\r\n\r\n") : NULL; int st = 0;
  if (!f || sscanf((char *)p, "HTTP/1.%*d %d", &st) != 1 || st != 200) { free(p); return -1; }
  *f = 0; char *c = strcasestr((char *)p, "\nContent-Length:"); if (!c) { free(p); return -1; }
  size_t cl = strtoul(c + 16, NULL, 10), ini = f + 4 - (char *)p; if (u - ini != cl) { free(p); return -1; }
  memmove(p, p + ini, cl); p[cl] = 0; b->p = p; b->n = cl; return 0;
}
static int campo(const char *j, const char *k, char *o, size_t n) {
  char b[64]; snprintf(b, sizeof b, "\"%s\":", k); const char *p = strstr(j, b); if (!p) return -1; p += strlen(b); while (*p == ' ') p++; size_t u = 0;
  if (*p == '"') for (p++; *p && *p != '"' && u + 1 < n; p++) o[u++] = *p; else for (; *p && !strchr(",}]", *p) && u + 1 < n; p++) o[u++] = *p;
  o[u] = 0; return 0;
}
static int texto(const char *url, char *o, size_t n) { Bytes b; if (garlic("GET", url, NULL, 0, &b)) return -1; int r = b.n < n ? 0 : -1; if (!r) memcpy(o, b.p, b.n + 1); free(b.p); return r; }

/* 1 = ha jogo aberto, 0 = nao, -1 = nao deu para saber */
static int jogo_aberto(void) {
#ifdef __PROSPERO__
  int m[4] = {1, 14, 8, 0}; size_t n = 0; if (sysctl(m, 4, NULL, &n, NULL, 0) || !n) return -1;
  n += 65536; uint8_t *p = malloc(n); if (!p) return -1; if (sysctl(m, 4, p, &n, NULL, 0)) { free(p); return -1; }
  int r = 0, q = 0; for (size_t i = 0; i + 0x1d0 < n;) { int z; memcpy(&z, p + i, 4); if (z < 0x1d0 || i + z > n) break; q++; if (!strncmp((char *)p + i + 0x1bf, "eboot.bin", 10)) r = 1; i += z; }
  free(p); return q < 5 ? -1 : r;
#else
  return access(PASTA "/JOGO", F_OK) == 0;
#endif
}
static int parado(void) {   /* sem jogo, sem copia do Garlic em andamento e com o fechamento ja assentado */
  int j = jogo_aberto(); if (j) return j > 0 ? erro("Há um jogo aberto. Salve, feche o jogo e tente de novo.") : erro("Não consegui saber se há jogo aberto, então não mexi.");
  static char b[8192]; char v[600];
  for (int i = 0; i < 180; i++) {
    if (texto("/api/cloud/auto_status", b, sizeof b)) return erro("O Garlic SaveMgr não respondeu. Abra ele no Payload Manager e tente de novo.");
    if (!campo(b, "auto_enabled", v, sizeof v) && !strcmp(v, "true") && !campo(b, "current_title", v, sizeof v) && *v) { if (i < 20) { sleep(1); continue; } return erro("O Garlic ainda vê um jogo aberto (%s).", v); }
    long long e = 0, ag = time(NULL); if (!campo(b, "last_event", v, sizeof v)) e = atoll(v); int pend = !campo(b, "pending_count", v, sizeof v) && atoi(v) > 0;
    if (texto("/api/cloud/status", b, sizeof b) || campo(b, "running", v, sizeof v)) return erro("O Garlic SaveMgr não respondeu direito.");
    if (strcmp(v, "true") && !pend && !(e && ag >= e && ag - e < ESPERA)) return jogo_aberto() ? erro("Há um jogo aberto. Feche e tente de novo.") : 0;
    sleep(1);
  }
  return erro("O Garlic ficou ocupado por mais de 3 minutos. Tente de novo mais tarde.");
}
static void desmonta(void) { Bytes b; if (!garlic("GET", "/api/unmount", NULL, 0, &b)) free(b.p); }
static int monta_save(void) {
  static char b[4096]; char v[1200], u[64]; Bytes s;
  if (texto("/api/status", b, sizeof b)) return erro("O Garlic SaveMgr não respondeu.");
  if (campo(b, "mounted", v, sizeof v) || strcmp(v, "false")) return erro("Já há um save aberto no Garlic. Feche ele lá e tente de novo.");
  if (garlic("GET", "/api/saves", NULL, 0, &s)) return erro("O Garlic não listou os saves.");
  int i = -1, k = 0; for (char *p = (char *)s.p; (p = strstr(p, "\"path\":\"")); k++) { p += 8; size_t z = strlen(SAVE); if (!strncmp(p, SAVE, z) && p[z] == '"') { i = k; break; } }
  free(s.p); if (i < 0) return erro("Não achei o %s de %s.", onde(), g_nome);
  snprintf(u, sizeof u, "/api/mount?idx=%d", i); if (garlic("GET", u, NULL, 0, &s)) { desmonta(); return erro("O Garlic não abriu o save."); }
  free(s.p);
  if (texto("/api/status", b, sizeof b) || campo(b, "save_path", v, sizeof v) || strcmp(v, SAVE)) { desmonta(); return erro("O Garlic abriu um save diferente do esperado, parei."); }
  return 0;
}
static int baixa(Bytes *b) { char u[64]; snprintf(u, sizeof u, "/api/download_file?name=%s", ARQ); if (garlic("GET", u, NULL, 0, b)) return erro("Não consegui ler o save."); if (b->n < 1024 || memcmp(b->p, "ASAV", 4)) { free(b->p); b->p = NULL; return erro("O arquivo lido não é um save do GTA VI."); } return 0; }
static int confere(const uint8_t *p, size_t n) { Bytes b; if (baixa(&b)) return -1; int r = b.n == n && !memcmp(b.p, p, n) ? 0 : -1; free(b.p); return r; }
static int envia(const uint8_t *p, size_t n) { Bytes b; char u[64]; snprintf(u, sizeof u, "/api/upload_file?name=%s", ARQ); if (garlic("POST", u, p, n, &b)) return -1; int r = strstr((char *)b.p, "\"ok\":true") ? 0 : -1; free(b.p); return r; }
static int pega_save(Bytes *b) { b->p = NULL; if (parado() || monta_save()) return -1; int r = baixa(b); desmonta(); return r; }

/* ---------- acoes ---------- */
static long long hora_do(const Bytes *a) { uint64_t v = 0; for (int i = 7; i >= 0; i--) v = v << 8 | a->p[0x20 + i]; return (long long)v; }
static int mesmo_save(const Bytes *a, long long visto) { return hora_do(a) == visto ? 0 : erro("O jogo salvou de novo depois que esta tela leu o slot. Atualizei a comparação: confira e repita."); }
static int faz_restaurar(const unsigned mk[3], long long visto) {
  Bytes P, a, n = {0}; char h[40], c[300]; static char res[2048];
  if (!mk[0] && !mk[1] && !mk[2]) return erro("Marque pelo menos um item.");
  if (perfil(&P)) return -1;
  if (pega_save(&a)) { free(P.p); return -1; }
  if (mesmo_save(&a, visto)) { free(P.p); free(a.p); return -1; }
  int r = restaurar(a.p, a.n, (char *)P.p, P.n, mk, time(NULL), &n, res, sizeof res); free(P.p);
  if (r < 0) { free(a.p); return erro("Não mexi no save: %s.", g_erro); }
  if (!r) { free(a.p); snprintf(g_txt, sizeof g_txt, "Já estava igual ao padrão. Nada mudou.%s%s", *res ? "\n" : "", res); return 0; }
  hora(h, sizeof h); snprintf(c, sizeof c, "%s/backups/%s_%s", DIRU, ARQ, h);
  if (grava(c, a.p, a.n)) { r = erro("Não consegui guardar o backup, então não mexi no save."); goto fim; }
  if (jogo_aberto()) { r = erro("Um jogo foi aberto no meio, então não mexi no save."); goto fim; }
  if (monta_save()) { r = -1; goto fim; }
  if (confere(a.p, a.n)) { desmonta(); r = erro("O save mudou no meio do caminho, então não mexi."); goto fim; }
  int ok = !envia(n.p, n.n) && !confere(n.p, n.n); desmonta();
  if (ok) { ok = !monta_save() && !confere(n.p, n.n); desmonta(); }
  if (ok) { snprintf(g_txt, sizeof g_txt, "Restaurado e conferido no %s.\n%s", onde(), res); r = 0; goto fim; }
  int v = !monta_save() && !envia(a.p, a.n) && !confere(a.p, a.n); desmonta();
  r = v ? erro("A gravação falhou e devolvi o save original. Nada mudou.") : erro("ATENÇÃO: a gravação falhou e não consegui devolver o original. Não abra o jogo. O backup está em %s", c);
fim: free(a.p); free(n.p); return r;
}
static int faz_guardar(const unsigned mk[3], long long visto) {
  Bytes P, a, n = {0}; char h[40], c[300], d[12]; static char res[2048];
  if (!mk[0] && !mk[1] && !mk[2]) return erro("Marque pelo menos um item.");
  if (perfil(&P)) return -1;
  if (pega_save(&a)) { free(P.p); return -1; }
  if (mesmo_save(&a, visto)) { free(P.p); free(a.p); return -1; }
  hora(h, sizeof h); memcpy(d, h, 10); d[10] = 0; int r = guardar(a.p, a.n, (char *)P.p, P.n, mk, d, &n, res, sizeof res); free(a.p);
  if (r < 0) { free(P.p); return erro("Não guardei: %s.", g_erro); }
  if (r) {
    snprintf(c, sizeof c, "%s/backups/perfil_%s.json", DIRU, h);
    if (grava(c, P.p, P.n) || grava(ARQA, P.p, P.n) || grava(ARQP, n.p, n.n)) r = erro("Não consegui gravar o novo padrão.");
  }
  free(P.p); free(n.p); if (r < 0) return -1;
  snprintf(g_txt, sizeof g_txt, "%s\n%s", r ? "Novo padrão guardado." : "O padrão já era esse, nada mudou.", res); return 0;
}
static int faz_voltar(void) {
  Bytes a, b; if (le_arq(ARQA, &a)) return erro("Ainda não há um padrão anterior."); if (perfil(&b)) { free(a.p); return -1; }
  int r = grava(ARQP, a.p, a.n) || grava(ARQA, b.p, b.n) ? erro("Não consegui trocar o padrão.") : 0;
  free(a.p); free(b.p); if (!r) snprintf(g_txt, sizeof g_txt, "Voltei ao padrão anterior."); return r;
}


/* ---------- leitura para a tela ---------- */
static int faz_slots(Bytes *o) {   /* numeros dos saves do usuario ativo, em ordem */
  Bytes s; int v[100], q = 0; char k0[260]; if (garlic("GET", "/api/saves", NULL, 0, &s)) return erro("O Garlic SaveMgr não respondeu. Abra ele no Payload Manager.");
  int z = snprintf(k0, sizeof k0, "\"path\":\"/user/home/%s/savedata_prospero/%s/sdimg_", g_uid, g_titulo);
  for (char *p = (char *)s.p; (p = strstr(p, k0)); ) {
    p += z; if (strncmp(p, "SAVEDATASARC", 12)) continue; p += 12;
    int k = 0, n = 0; while (k < 4 && p[k] >= '0' && p[k] <= '9') n = n * 10 + p[k++] - '0';
    if (k == 4 && p[4] == '"' && n < 100 && q < 100) { int j = q++; while (j && v[j - 1] > n) { v[j] = v[j - 1]; j--; } v[j] = n; }
  }
  free(s.p); if (!q) return erro("Não achei saves do GTA VI de %s.", g_nome);
  if (!(o->p = malloc(q * 4 + 140))) return erro("Sem memória."); o->n = sprintf((char *)o->p, "{\"ok\":true,\"uid\":\"%s\",\"nome\":\"%s\",\"slots\":[", g_uid, g_nome); for (int i = 0; i < q; i++) o->n += sprintf((char *)o->p + o->n, "%s%d", i ? "," : "", v[i]);
  o->n += sprintf((char *)o->p + o->n, "]}"); return 0;
}
static int faz_ler(Bytes *o) {
  Bytes P, a, e, d; if (perfil(&P)) return -1; if (pega_save(&a)) { free(P.p); return -1; }
  int r = estado(a.p, a.n, (char *)P.p, P.n, &e); free(a.p); if (r) { free(P.p); return erro("Não consegui entender este save: %s.", g_erro); }
  r = padrao((char *)P.p, P.n, &d); free(P.p); if (r) { free(e.p); return erro("Não consegui ler o padrão: %s.", g_erro); }
  size_t n = e.n + d.n + 60; o->p = malloc(n); if (!o->p) r = erro("Sem memória."); else o->n = snprintf((char *)o->p, n, "{\"ok\":true,\"save\":%s,\"pad\":%s}", (char *)e.p, (char *)d.p);
  free(e.p); free(d.p); return r;
}

/* ---------- painel ---------- */
static const char *FOTO[3] = {"fundo", "ql", "qj"};
static int foto_de(const char *n, char *c, size_t cn) { for (int i = 0; i < 3; i++) if (!strcmp(n, FOTO[i])) { snprintf(c, cn, PASTA "/fotos/%s.jpg", n); return 0; } return -1; }
static void responde(int s, const char *st, const char *tipo, const void *p, size_t n) { char h[300]; int k = snprintf(h, sizeof h, "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %zu\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nX-Frame-Options: DENY\r\nConnection: close\r\n\r\n", st, tipo, n); if (!manda(s, h, k)) manda(s, p, n); }
#define JSON "application/json; charset=utf-8"
#define NADA() responde(s, "404 Not Found", "text/plain", "", 0)
static void resp_acao(int s, int r) {
  static char o[8192]; size_t u = snprintf(o, sizeof o, "{\"ok\":%s,\"texto\":\"", r ? "false" : "true");
  for (const char *p = g_txt; *p && u < sizeof o - 16; p++) { if (*p == '\n') { o[u++] = '\\'; o[u++] = 'n'; } else if (*p == '"' || *p == '\\') { o[u++] = '\\'; o[u++] = *p; } else if ((unsigned char)*p >= 32) o[u++] = *p; }
  memcpy(o + u, "\"}", 3); responde(s, "200 OK", JSON, o, u + 2);
}
static void resp_leitura(int s, int r, Bytes *b) { if (r) resp_acao(s, -1); else responde(s, "200 OK", JSON, b->p, b->n); free(b->p); }
static pthread_mutex_t g_vez = PTHREAD_MUTEX_INITIALIZER; static volatile int g_fim;
#define FOTO_MAX (6u << 20)
static int do_usuario(const char *visto) { if (usuario()) return -1; return strcmp(visto, g_uid) ? erro("O usuário ativo do PS5 mudou para %s. Atualizei a tela: confira e repita.", g_nome) : 0; }
static void atende(int s, const char *m, const char *u, int nosso, const uint8_t *corpo, size_t cn) {
  char c[200]; Bytes b = {0}; int n, r; unsigned mk[3]; long long visto; char uv[9];
  if (!strcmp(m, "GET") && !strcmp(u, "/")) { responde(s, "200 OK", "text/html; charset=utf-8", pagina_ini, pagina_fim - pagina_ini); return; }
  if (!strcmp(m, "GET") && !strncmp(u, "/foto/", 6)) { char k[12]; snprintf(k, sizeof k, "%.10s", u + 6); char *q = strchr(k, '?'); if (q) *q = 0; if (foto_de(k, c, sizeof c) || le_arq(c, &b)) { NADA(); return; } responde(s, "200 OK", "image/jpeg", b.p, b.n); free(b.p); return; }
  if (!nosso) { NADA(); return; }   /* so a nossa pagina manda este cabecalho */
  if (!strcmp(m, "GET") && !strcmp(u, "/api/estado")) {
    static char g[8192]; char d[40] = "?", o[1000]; Bytes P; int us = usuario(); char av[400] = ""; if (us) snprintf(av, sizeof av, "%.390s", g_txt); if (!us && !perfil(&P)) { if (campo((char *)P.p, "atualizado", d, sizeof d)) strcpy(d, "?"); for (char *z = d; *z; z++) if (!strchr("0123456789-", *z)) *z = '?'; free(P.p); }
    int f[3]; for (int i = 0; i < 3; i++) { foto_de(FOTO[i], c, sizeof c); f[i] = !access(c, F_OK); }
    n = snprintf(o, sizeof o, "{\"versao\":\"" VERSAO "\",\"uid\":\"%s\",\"nome\":\"%s\",\"aviso\":\"%s\",\"padrao\":\"%s\",\"jogo\":%d,\"garlic\":%s,\"anterior\":%s,\"fotos\":[%d,%d,%d]}", us ? "" : g_uid, us ? "" : g_nome, av, d, jogo_aberto(), texto("/api/status", g, sizeof g) ? "false" : "true", us || access(ARQA, F_OK) ? "false" : "true", f[0], f[1], f[2]); responde(s, "200 OK", JSON, o, n); return;
  }
  if (!strcmp(m, "GET") && !strcmp(u, "/api/slots")) { r = usuario() ? -1 : faz_slots(&b); resp_leitura(s, r, &b); return; }
  if (!strcmp(m, "GET") && sscanf(u, "/api/ler?s=%d&u=%8[0-9a-f]", &n, uv) == 2 && n >= 0 && n <= ULTIMO) { r = do_usuario(uv); if (!r) { usa_slot(n); r = faz_ler(&b); } resp_leitura(s, r, &b); return; }
  if (strcmp(m, "POST")) { NADA(); return; }
  if (!strncmp(u, "/api/foto?n=", 12)) {
    if (foto_de(u + 12, c, sizeof c)) { NADA(); return; }
    if (cn < 100 || corpo[0] != 0xff || corpo[1] != 0xd8) r = erro("Não recebi uma foto válida."); else { r = grava(c, corpo, cn) ? erro("Não consegui guardar a foto no console.") : 0; if (!r) snprintf(g_txt, sizeof g_txt, "Foto guardada."); }
    resp_acao(s, r); return;
  }
  if (!strcmp(u, "/api/semfotos")) { r = 0; for (int i = 0; i < 3; i++) { foto_de(FOTO[i], c, sizeof c); if (unlink(c) && errno != ENOENT) r = -1; } snprintf(g_txt, sizeof g_txt, r ? "Não consegui tirar todas as fotos." : "Fotos retiradas."); resp_acao(s, r); return; }
  int g = !strncmp(u, "/api/guardar?", 13);
  if ((g || !strncmp(u, "/api/restaurar?", 15)) && sscanf(strchr(u, '?'), "?s=%d&u=%8[0-9a-f]&t=%lld&l=%u&j=%u&d=%u", &n, uv, &visto, mk, mk + 1, mk + 2) == 6 && n >= 0 && n <= ULTIMO) { r = do_usuario(uv); if (!r) usa_slot(n); r = r ? r : g ? faz_guardar(mk, visto) : faz_restaurar(mk, visto); }
  else if (sscanf(u, "/api/voltar?u=%8[0-9a-f]", uv) == 1) { r = do_usuario(uv); if (!r) r = faz_voltar(); }
  else if (!strcmp(u, "/api/fechar")) { snprintf(g_txt, sizeof g_txt, "Painel fechado."); resp_acao(s, 0); g_fim = 1; return; }
  else { NADA(); return; }
  avisa("JayLu: %s", g_txt); resp_acao(s, r);
}
static void *conversa(void *v) {   /* uma linha por conexao; as acoes passam uma de cada vez */
  int s = (int)(intptr_t)v, n = 0; char q[8192], m[8] = "", u[200] = "", *f = NULL; uint8_t *c = NULL; size_t cn = 0, tem = 0;
  struct timeval t = {15, 0}; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof t); setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &t, sizeof t); q[0] = 0;
  while (!f && n < (int)sizeof q - 1) { ssize_t r = recv(s, q + n, sizeof q - 1 - n, 0); if (r < 0 && errno == EINTR) continue; if (r <= 0) break; n += r; q[n] = 0; f = strstr(q, "\r\n\r\n"); }
  if (f) {
    *f = 0; tem = n - (f + 4 - q); sscanf(q, "%7s %199s", m, u); char *l = strcasestr(q, "\nContent-Length:"); if (l) cn = strtoul(l + 16, NULL, 10);
    int nosso = strcasestr(q, "\nX-Visual: 1") != NULL, ok = 1;
    if (cn && (!nosso || cn > FOTO_MAX || !(c = malloc(cn)))) ok = 0;
    if (ok && cn) { if (tem > cn) tem = cn; memcpy(c, f + 4, tem); while (tem < cn) { ssize_t r = recv(s, c + tem, cn - tem, 0); if (r < 0 && errno == EINTR) continue; if (r <= 0) { ok = 0; break; } tem += r; } }
    if (ok) { pthread_mutex_lock(&g_vez); if (!g_fim) atende(s, m, u, nosso, c, cn); pthread_mutex_unlock(&g_vez); }
    free(c);
  }
  shutdown(s, SHUT_WR); close(s); return NULL;
}
static void endereco(char *o, size_t n) {
  snprintf(o, n, "IP-do-PS5");
#ifdef __PROSPERO__
  struct ifaddrs *a, *i; if (getifaddrs(&a)) return;
  for (i = a; i; i = i->ifa_next) if (i->ifa_addr && i->ifa_addr->sa_family == AF_INET) { uint32_t v = ntohl(((struct sockaddr_in *)i->ifa_addr)->sin_addr.s_addr); if (v && v >> 24 != 127) { snprintf(o, n, "%u.%u.%u.%u", v >> 24, v >> 16 & 255, v >> 8 & 255, v & 255); break; } }
  freeifaddrs(a);
#endif
}
int main(void) {
  signal(SIGPIPE, SIG_IGN); mkdir(PASTA, 0777); mkdir(PASTA "/usuarios", 0777); mkdir(PASTA "/fotos", 0777);
#ifdef __PROSPERO__
  sceUserServiceInitialize(NULL);
#endif
  int s = socket(AF_INET, SOCK_STREAM, 0), um = 1; struct sockaddr_in a; memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons(PORTA);
  if (s < 0) { avisa("JayLu: não consegui abrir a rede."); return 1; }
  setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &um, sizeof um); char ip[40]; endereco(ip, sizeof ip);
  if (bind(s, (struct sockaddr *)&a, sizeof a) || listen(s, 16)) { avisa("JayLu: o painel já está aberto em http://%s:%d", ip, PORTA); return 1; }
  avisa("JayLu pronto. No celular, abra http://%s:%d", ip, PORTA);
  pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstacksize(&at, 1 << 20); pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
  for (int falha = 0; !g_fim;) {
    struct pollfd p = {s, POLLIN, 0}; int k = poll(&p, 1, 500); if (!k || (k < 0 && errno == EINTR)) continue;
    int c = accept(s, NULL, NULL); if (c < 0) { if (errno == EINTR || errno == ECONNABORTED) continue; if (++falha > 30) break; sleep(1); continue; }
    falha = 0; pthread_t th; if (pthread_create(&th, &at, conversa, (void *)(intptr_t)c)) close(c);
  }
  close(s); sleep(1); pthread_mutex_lock(&g_vez); avisa("JayLu: painel fechado."); return 0;
}
