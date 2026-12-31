/* Restaurador de atributos (GTA VI): nucleo portatil, sem rede nem arquivos. */
#pragma once
#include <stddef.h>
#include <stdint.h>
typedef struct { uint8_t *p; size_t n; } Bytes;
extern char g_erro[256];
uint32_t crc32_de(const uint8_t *p, size_t n);
/* asav: 0 = ok. dec confere todas as somas. */
int asav_dec(const uint8_t *raw, size_t n, Bytes *j);
int asav_enc(const uint8_t *j, size_t jn, const uint8_t *modelo, uint64_t agora, Bytes *out);
enum { I_ROSTO, I_CORPO, I_CABELO, I_COR, I_BARBA, I_CORBARBA, I_MAQUIAGEM, I_UNHAS, I_TATUAGEM, I_PIERCING, I_BANHO, I_SALVO, I_FORCA, I_FOLEGO, I_FOCO, I_SAUDE, I_LUTA, I_PESO, I_CRIME, I_REL, NITEM };
extern const char *ITEM_ID[NITEM];
/* marca[0] = Lucia, marca[1] = Jason (um bit por item), marca[2] = relacionamento (0 ou 1). resumo: texto do que mudou.
 * restaurar: -1 erro (g_erro), 0 nada a mudar, 1 mudou (out preenchido e conferido).
 * guardar: -1 erro, 0 ja era o padrao, 1 out = perfil.json novo.
 * estado e padrao: 0 = ok, out = JSON com as pecas e valores de cada item. */
int restaurar(const uint8_t *raw, size_t n, const char *perfil, size_t pn, const unsigned marca[3], uint64_t agora, Bytes *out, char *resumo, size_t rn);
int guardar(const uint8_t *raw, size_t n, const char *perfil, size_t pn, const unsigned marca[3], const char *data, Bytes *out, char *resumo, size_t rn);
int estado(const uint8_t *raw, size_t n, const char *perfil, size_t pn, Bytes *out);
int padrao(const char *perfil, size_t pn, Bytes *out);
