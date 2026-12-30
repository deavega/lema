/* Platform PSP: GU, tombol, berkas. Menggambar hanya saat ada perubahan supaya hemat baterai. */
#include "gfx.h"
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <psppower.h>
#include <pspaudio.h>
#include <psprtc.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>
PSP_MODULE_INFO("Lema", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(1024);      /* seluruh aplikasi cukup 1 MB heap */

static unsigned __attribute__((aligned(64))) list[1 << 15];
static u32 __attribute__((aligned(16))) clut[16];
static volatile int quit; static char dir[256];
typedef struct { u16 u, v; u32 c; s16 x, y, z, _; } VT;
#define MAXQ 512
static VT q[MAXQ * 2]; static int nq; static const u8 *cur, *bound;      /* cur = tekstur antrian, 0 = polos */
static int texon = -1;

static void flush_(void) {
    if (!nq) return;
    if (cur) {
        if (texon != 1) { sceGuEnable(GU_TEXTURE_2D); texon = 1; }
        VT *m = sceGuGetMemory(nq * 2 * sizeof(VT)); memcpy(m, q, nq * 2 * sizeof(VT));
        sceGuDrawArray(GU_SPRITES, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, nq * 2, 0, m);
    } else {
        if (texon != 0) { sceGuDisable(GU_TEXTURE_2D); texon = 0; }
        VT *m = sceGuGetMemory(nq * 2 * sizeof(VT)); memcpy(m, q, nq * 2 * sizeof(VT));
        sceGuDrawArray(GU_SPRITES, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, nq * 2, 0, m);
    }
    nq = 0;
}
static void use(const Tex *t) {
    const u8 *p = t ? t->px : 0; if (nq && (cur != p || nq >= MAXQ)) flush_(); cur = p;
    if (t && bound != p) { sceGuTexImage(0, t->w, t->h, t->w, p); bound = p; }
}
static inline void quad(int u, int v, int w, int h, int x, int y, u32 c0, u32 c1) { VT *a = &q[nq++ * 2]; a[0] = (VT){u, v, c0, x, y, 0, 0}; a[1] = (VT){u + w, v + h, c1, x + w, y + h, 0, 0}; }
void px_rect(int x, int y, int w, int h, u32 c) { if (w <= 0 || h <= 0) return; use(0); quad(0, 0, 0, 0, x, y, c, c); q[nq * 2 - 1].x = x + w; q[nq * 2 - 1].y = y + h; }
void px_spr(const Tex *t, int u, int v, int w, int h, int x, int y, u32 c) { if (x >= SW || y >= SH || x + w <= 0 || y + h <= 0) return; use(t); quad(u, v, w, h, x, y, c, c); }
void px_grad(int x, int y, int w, int h, u32 t, u32 b) {
    flush_(); cur = 0; if (texon != 0) { sceGuDisable(GU_TEXTURE_2D); texon = 0; }
    VT *m = sceGuGetMemory(4 * sizeof(VT)); m[0] = (VT){0, 0, t, x, y, 0, 0}; m[1] = (VT){0, 0, t, x + w, y, 0, 0}; m[2] = (VT){0, 0, b, x, y + h, 0, 0}; m[3] = (VT){0, 0, b, x + w, y + h, 0, 0};
    sceGuShadeModel(GU_SMOOTH); sceGuDrawArray(GU_TRIANGLE_STRIP, GU_TEXTURE_16BIT | GU_COLOR_8888 | GU_VERTEX_16BIT | GU_TRANSFORM_2D, 4, 0, m); sceGuShadeModel(GU_FLAT);
}
void px_clip(int x, int y, int w, int h) {
    flush_(); if (!w) { sceGuScissor(0, 0, SW, SH); return; }
    int x1 = x + w, y1 = y + h; if (x < 0) x = 0; if (y < 0) y = 0; if (x1 > SW) x1 = SW; if (y1 > SH) y1 = SH; if (x1 <= x) x1 = x + 1; if (y1 <= y) y1 = y + 1;
    sceGuScissor(x, y, x1 - x, y1 - y);
}
/* simpan ke berkas sementara lalu ganti nama: posisi baca tidak rusak walau baterai habis */
void plat_save(const void *p, int n) {
    char a[300], b[300]; snprintf(a, 300, "%ssave.tmp", dir); snprintf(b, 300, "%ssave.dat", dir);
    SceUID f = sceIoOpen(a, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777); if (f < 0) return;
    int ok = sceIoWrite(f, p, n) == n; sceIoClose(f); if (ok) { sceIoRemove(b); sceIoRename(a, b); }
}
static int rd(const char *n, void *p, int sz) { char a[300]; snprintf(a, 300, "%s%s", dir, n); SceUID f = sceIoOpen(a, PSP_O_RDONLY, 0); if (f < 0) return 0; int r = 0, k; while (r < sz && (k = sceIoRead(f, (char *)p + r, sz - r > 262144 ? 262144 : sz - r)) > 0) r += k; sceIoClose(f); return r; }
int plat_load(void *p, int n) { int r = rd("save.dat", p, n); return r == n ? r : rd("save.tmp", p, n); }

/* ================= suara kata ================= */
#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"
#define CLIP 16384
static mp3dec_t dec; static u8 __attribute__((aligned(64))) klip[CLIP + 64]; static s16 pcm[MINIMP3_MAX_SAMPLES_PER_FRAME], __attribute__((aligned(64))) obuf[2][1152 * 2];
static volatile int agen, abusy, aaks, aid; static int apunya[2]; static u32 ajml[2];
static void nama_suara(char *a, int us) { snprintf(a, 300, "%s%s", dir, us ? "suara_us.dat" : "suara_uk.dat"); }
static void cek_suara(void) { for (int k = 0; k < 2; k++) { char a[300]; u32 h[2]; nama_suara(a, k); SceUID f = sceIoOpen(a, PSP_O_RDONLY, 0); if (f < 0) continue; if (sceIoRead(f, h, 8) == 8 && !memcmp(h, "LSU1", 4)) apunya[k] = 1, ajml[k] = h[1]; sceIoClose(f); } }
int aud_ada(int us) { return apunya[us]; }
void aud_kata(int us, int id) { aaks = us; aid = id; abusy = 1; agen++; }
int aud_sibuk(void) { return abusy; }
static volatile int akosong; int aud_kosong(void) { int k = akosong; akosong = 0; return k; }
static int athread(SceSize z, void *p) {
    int hz = 0, ns = 0, w = 0, g0 = 0;
    while (!quit) {
        if (agen == g0) { if (hz && sceAudioSRCChRelease() >= 0) hz = 0; sceKernelDelayThread(10000); continue; }
        int g = g0 = agen, us = aaks, id = aid, n = 0; char a[300]; nama_suara(a, us);
        SceUID f = (u32)id < ajml[us] ? sceIoOpen(a, PSP_O_RDONLY, 0) : -1;   /* dibuka per kata: aman sesudah mode tidur */
        if (f >= 0) { u32 o[2]; sceIoLseek32(f, 8 + id * 4, PSP_SEEK_SET); if (sceIoRead(f, o, 8) == 8 && o[1] > o[0] && o[1] - o[0] <= CLIP) { sceIoLseek32(f, o[0], PSP_SEEK_SET); n = sceIoRead(f, klip, o[1] - o[0]); } sceIoClose(f); }
        if (n <= 0 && g == agen) akosong = 1;
        mp3dec_init(&dec); int pos = 0;
        while (g == agen && !quit && pos < n) {
            mp3dec_frame_info_t in; int k = mp3dec_decode_frame(&dec, klip + pos, n - pos, pcm, &in); if (!in.frame_bytes) break; pos += in.frame_bytes; if (!k) continue;
            if (hz != in.hz || ns != k) { while (hz && sceAudioSRCChRelease() < 0) sceKernelDelayThread(2000); hz = 0; if (sceAudioSRCChReserve(k, in.hz, 2) < 0) break; hz = in.hz; ns = k; }
            s16 *o = obuf[w]; for (int i = 0; i < k; i++) o[2 * i] = o[2 * i + 1] = pcm[i * in.channels];
            sceKernelDcacheWritebackRange(o, k * 4); sceAudioSRCOutputBlocking(PSP_AUDIO_VOLUME_MAX, o); w ^= 1;
        }
        if (g == agen) abusy = 0;
    }
    return 0;
}

/* ================= data & lain-lain ================= */
static SceUID fdat = -1;
int dat_read(u32 off, void *p, int n) {
    for (int k = 0; k < 4; k++) {                          /* berkas dibuka ulang bila putus sesudah mode tidur */
        if (fdat < 0) { char a[300]; snprintf(a, 300, "%skamus.dat", dir); fdat = sceIoOpen(a, PSP_O_RDONLY, 0); }
        if (fdat >= 0 && sceIoLseek32(fdat, off, PSP_SEEK_SET) == (int)off) { int r = 0, j; while (r < n && (j = sceIoRead(fdat, (char *)p + r, n - r)) > 0) r += j; if (r == n) return 1; }
        if (fdat >= 0) sceIoClose(fdat); fdat = -1; sceKernelDelayThread(150000);
    }
    return 0;
}
void *mem_alloc(int n) { return memalign(64, (n + 63) & ~63); }
u32 plat_seed(void) { return sceKernelGetSystemTimeLow(); }
int plat_hari(void) { ScePspDateTime t; sceRtcGetCurrentClockLocalTime(&t); return t.year * 372 + t.month * 31 + t.day; }

static int exit_cb(int a, int b, void *c) { quit = 1; return 0; }
static int cbth(SceSize a, void *b) { sceKernelRegisterExitCallback(sceKernelCreateCallback("exit", exit_cb, 0)); sceKernelSleepThreadCB(); return 0; }

static void *fbp[2]; static int back = 1;
static void begin(void) {
    sceGuStart(GU_DIRECT, list); sceGuDrawBufferList(GU_PSM_8888, fbp[back], 512); texon = -1; cur = bound = 0; nq = 0;
    sceGuScissor(0, 0, SW, SH);
    sceGuTexMode(GU_PSM_T4, 0, 0, GU_TRUE); sceGuClutMode(GU_PSM_8888, 0, 0xff, 0); sceGuClutLoad(2, clut); sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA); sceGuTexFilter(GU_NEAREST, GU_NEAREST); sceGuTexWrap(GU_CLAMP, GU_CLAMP);
    sceGuEnable(GU_BLEND); sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0); sceGuShadeModel(GU_FLAT);
}
static void end(void) {
    flush_(); sceGuFinish(); sceGuSync(0, 0); sceDisplayWaitVblankStart();
    sceDisplaySetFrameBuf((void *)(0x44000000 + (u32)fbp[back]), 512, PSP_DISPLAY_PIXEL_FORMAT_8888, PSP_DISPLAY_SETBUF_NEXTFRAME); back ^= 1;
}
static void message(const char *s) { pspDebugScreenInit(); pspDebugScreenPrintf("\n\n  %s\n\n  Tekan HOME untuk keluar.", s); while (!quit) sceDisplayWaitVblankStart(); sceKernelExitGame(); }

#ifdef BENCH
extern char __data_start[] __attribute__((weak)); 
static void bench(void) {
    char o[400]; struct mallinfo mi = mallinfo(); u32 t = sceKernelGetSystemTimeLow(); int id = 0; for (int i = 0; i < 20; i++) { static u8 b[4096]; dat_read(2000000 + i * 300000, b, 3000); } t = sceKernelGetSystemTimeLow() - t;
    int n = snprintf(o, 400, "heap terpakai %d K; RAM bebas %d K, blok terbesar %d K; baca entri %u us\n", mi.uordblks / 1024, sceKernelTotalFreeMemSize() / 1024, sceKernelMaxFreeMemSize() / 1024, (unsigned)t / 20); (void)id;
    aud_kata(1, 4371); u32 c0 = sceKernelGetSystemTimeLow(); sceKernelDelayThread(30000); while (abusy) sceKernelDelayThread(5000); n += snprintf(o + n, 100, "putar kata %u ms\n", (unsigned)(sceKernelGetSystemTimeLow() - c0) / 1000);
    int f = sceIoOpen("ms0:/bench.txt", PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777); sceIoWrite(f, o, n); sceIoClose(f);
}
#endif
int main(int argc, char **argv) {
    int t = sceKernelCreateThread("cb", cbth, 0x11, 0x1000, 0, 0); if (t >= 0) sceKernelStartThread(t, 0, 0);
    if (argc && argv[0]) { snprintf(dir, sizeof dir, "%s", argv[0]); char *s = strrchr(dir, '/'); if (s) s[1] = 0; else dir[0] = 0; }
    fbp[0] = (void *)0; fbp[1] = (void *)(512 * 272 * 4);
    { u32 *v = (u32 *)0x44000000; for (int i = 0; i < 512 * 272; i++) v[i] = HEX(0xE3F8EF); sceDisplaySetMode(0, SW, SH); sceDisplaySetFrameBuf(v, 512, PSP_DISPLAY_PIXEL_FORMAT_8888, PSP_DISPLAY_SETBUF_NEXTFRAME); }
    sceKernelDcacheWritebackAll();
    for (int i = 0; i < 16; i++) clut[i] = 0xffffffu | ((u32)(i * 17) << 24);
    sceKernelDcacheWritebackAll();
    sceGuInit(); sceGuStart(GU_DIRECT, list); sceGuDrawBuffer(GU_PSM_8888, fbp[1], 512); sceGuDispBuffer(SW, SH, fbp[0], 512); sceGuOffset(2048 - SW / 2, 2048 - SH / 2); sceGuViewport(2048, 2048, SW, SH);
    sceGuEnable(GU_SCISSOR_TEST); sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_CULL_FACE); sceGuDisable(GU_DITHER); sceGuFinish(); sceGuSync(0, 0); sceGuDisplay(GU_TRUE);
    if (!app_init()) message("kamus.dat tidak ditemukan atau rusak. Salin ulang seluruh folder Lema.");
    sceKernelDcacheWritebackAll(); cek_suara();
    int at_ = sceKernelCreateThread("suara", athread, 0x18, 0x8000, PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU, 0); if (at_ >= 0) sceKernelStartThread(at_, 0, 0);
    sceCtrlSetSamplingCycle(0); sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    static const u32 M[12] = {PSP_CTRL_UP, PSP_CTRL_DOWN, PSP_CTRL_LEFT, PSP_CTRL_RIGHT, PSP_CTRL_CROSS, PSP_CTRL_CIRCLE, PSP_CTRL_SQUARE, PSP_CTRL_TRIANGLE, PSP_CTRL_LTRIGGER, PSP_CTRL_RTRIGGER, PSP_CTRL_START, PSP_CTRL_SELECT};
#ifdef BENCH
    bench();
#endif
    while (!quit) {
        SceCtrlData c; sceCtrlPeekBufferPositive(&c, 1); u32 k = 0; for (int i = 0; i < 12; i++) if (c.Buttons & M[i]) k |= 1u << i;
        if (app_update(k, c.Lx - 128, c.Ly - 128)) { begin(); app_draw(); end(); } else sceDisplayWaitVblankStart();
    }
    app_flush(); sceGuTerm(); sceKernelExitGame(); return 0;
}
