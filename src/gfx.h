#pragma once
#include <stdint.h>
typedef uint32_t u32; typedef uint16_t u16; typedef uint8_t u8; typedef int8_t s8; typedef int16_t s16;
#define SW 480
#define SH 272
#define HEX(h) (0xff000000u | (((h) & 0xff) << 16) | ((h) & 0xff00) | (((h) >> 16) & 0xff))   /* PSP: ABGR */
#define ALPHA(c, a) (((c) & 0xffffffu) | ((u32)(a) << 24))
typedef struct { const u8 *px; u16 w, h; } Tex;            /* T4 swizzled */
/* disediakan platform (main.c di PSP, host.c di komputer) */
void px_rect(int x, int y, int w, int h, u32 c);
void px_grad(int x, int y, int w, int h, u32 top, u32 bot);
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c);
void px_clip(int x, int y, int w, int h);                  /* w = 0: seluruh layar */
void *mem_alloc(int n);                                    /* rata 64 bita, tidak pernah dibebaskan */
int dat_read(u32 off, void *p, int n);                     /* baca potongan kamus.dat; 1 = berhasil */
void plat_save(const void *p, int n);
int plat_load(void *p, int n);
u32 plat_seed(void);                                       /* angka acak/waktu */
int plat_hari(void);                                       /* nomor hari, untuk kata hari ini */
int aud_ada(int aksen);                                    /* berkas suara terpasang? 0 = UK, 1 = US */
void aud_kata(int aksen, int id);                          /* putar lema ke-id */
int aud_sibuk(void);
int aud_kosong(void);                                      /* 1 sekali saja bila kata terakhir tidak punya suara */
enum { K_UP = 1, K_DOWN = 2, K_LEFT = 4, K_RIGHT = 8, K_X = 16, K_O = 32, K_S = 64, K_T = 128, K_L = 256, K_R = 512, K_START = 1024, K_SELECT = 2048 };
/* inti aplikasi */
int app_init(void);
int app_update(u32 held, int ax, int ay);                  /* 60x/detik; 1 = gambar ulang */
void app_draw(void);
void app_flush(void);
