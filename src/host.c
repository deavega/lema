/* Simulator di komputer: host kamus.dat save.bin outdir < skrip tombol */
#include "gfx.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static u32 fb[SW * SH]; static int c0, c1 = SH, l0, l1 = SW; static const char *svp; long nspr; static FILE *fd; long nbaca, nbyte; static long tot;
static void put(int x, int y, u32 c, int a) { if (x < l0 || x >= l1 || y < c0 || y >= c1) return; u32 *d = &fb[y * SW + x], o = 0; for (int s = 0; s < 24; s += 8) { int q = (*d >> s) & 255, p = (c >> s) & 255; o |= (u32)((q * (255 - a) + p * a + 127) / 255) << s; } *d = o; }
void px_clip(int x, int y, int w, int h) { if (!w) { l0 = c0 = 0; l1 = SW; c1 = SH; return; } l0 = x; c0 = y; l1 = x + w; c1 = y + h; }
void px_rect(int x, int y, int w, int h, u32 c) { for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++) put(i, j, c, c >> 24); }
void px_grad(int x, int y, int w, int h, u32 t, u32 b) { for (int j = 0; j < h; j++) { u32 c = 0xff000000; for (int s = 0; s < 24; s += 8) c |= (u32)(((t >> s & 255) * (h - j) + (b >> s & 255) * j) / h) << s; px_rect(x, y + j, w, 1, c); } }
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) {
    if (!t->px || u + w > t->w || v + h > t->h) { printf("SPRITE SALAH %d %d %d %d\n", u, v, w, h); abort(); } nspr++;
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int X = (u + i) >> 1, Y = v + j, bw = t->w >> 1; int off = (Y / 8) * bw * 8 + (X / 16) * 128 + (Y % 8) * 16 + X % 16; int a = t->px[off] >> (((u + i) & 1) * 4) & 15; if (a) put(x + i, y + j, c, a * 17 * (int)(c >> 24) / 255); }
}
void *mem_alloc(int n) { tot += n; return aligned_alloc(64, (n + 63) & ~63); }
int dat_read(u32 o, void *p, int n) { nbaca++; nbyte += n; return !fseek(fd, o, 0) && (int)fread(p, 1, n, fd) == n; }
void plat_save(const void *p, int n) { FILE *f = fopen(svp, "wb"); fwrite(p, 1, n, f); fclose(f); }
int plat_load(void *p, int n) { FILE *f = fopen(svp, "rb"); if (!f) return 0; n = fread(p, 1, n, f); fclose(f); return n; }
u32 plat_seed(void) { static u32 s = 5; return s += 77; } int plat_hari(void) { return 20817; }
int aud_ada(int a) { return 1; } static int sb; void aud_kata(int a, int id) { printf("suara %d %d\n", a, id); sb = 30; } int aud_sibuk(void) { return sb ? sb-- : 0; }
int aud_kosong(void) { return 0; }
static void shot(const char *d, const char *n) { char b[300]; snprintf(b, 300, "%s/%s.ppm", d, n); FILE *f = fopen(b, "wb"); fprintf(f, "P6 %d %d 255\n", SW, SH); for (int i = 0; i < SW * SH; i++) { u8 q[3] = {fb[i], fb[i] >> 8, fb[i] >> 16}; fwrite(q, 1, 3, f); } fclose(f); }
static void tekan(u32 b, int n) { while (n--) if (app_update(b, 0, 0)) app_draw(); for (int i = 0; i < 2; i++) if (app_update(0, 0, 0)) app_draw(); }
static int kx, ky; static void ketik(int c) { static const char *R[3] = {"qwertyuiop", "asdfghjkl-", "zxcvbnm'_<"}; for (int y = 0; y < 3; y++) { const char *p = strchr(R[y], c); if (!p) continue; int x = p - R[y]; while (kx < x) tekan(K_RIGHT, 1), kx++; while (kx > x) tekan(K_LEFT, 1), kx--; while (ky < y) tekan(K_DOWN, 1), ky++; while (ky > y) tekan(K_UP, 1), ky--; tekan(K_X, 1); return; } }
int main(int c, char **v) {
    fd = fopen(v[1], "rb"); svp = v[2]; if (!fd || !app_init()) return puts("data rusak"), 1; printf("RAM data %ld K\n", tot / 1024); char w[64]; const char *K = "udlrxostLRPE";
    while (scanf("%63s", w) == 1) {
        if (*w == '@') { for (int i = 0; i < 40; i++) if (app_update(0, 0, 0)) app_draw(); nspr = 0; app_draw(); shot(v[3], w + 1); printf("%s sprite=%ld baca=%ld/%ldK\n", w + 1, nspr, nbaca, nbyte / 1024); nbaca = nbyte = 0; continue; }
        if (*w == '=') { for (char *p = w + 1; *p; p++) ketik(*p); continue; }
        if (*w == '.') { int k = atoi(w + 1); while (k--) if (app_update(0, 0, 0)) app_draw(); continue; }
        if (!strcmp(w, "RAND")) { srand(9); for (int i = 0; i < 120000; i++) { u32 k = rand() % 3 ? 0 : 1u << (rand() % 12); if (k == K_START && rand() % 3) k = K_X; int h = rand() % 5 ? 1 : 30; int ay = rand() % 30 ? 0 : 127 - rand() % 255; while (h--) if (app_update(k, 0, ay) && rand() % 8 == 0) app_draw(); } puts("RAND ok"); continue; }
        int m = 1; char *p = w; if (*p >= '0' && *p <= '9') m = strtol(p, &p, 10); while (m--) tekan(1u << (strchr(K, *p) - K), 1);
    }
    app_flush(); return 0;
}
