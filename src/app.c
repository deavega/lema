/* Lema - kamus Inggris-Indonesia ringan untuk PSP. Inti aplikasi (bebas platform).
   Hanya daftar kata yang tinggal di RAM; isi tiap entri dibaca dari kartu saat dibuka. */
#include "gfx.h"
#include "gen.h"
#include "bunyi.h"
#include <string.h>
#include <stdio.h>

/* ================= data ================= */
typedef struct { u16 cp, x, y; u8 w, h; s8 l, t; u8 adv, pg; } Gl;
typedef struct { u16 g0, n, px, asc; } Fo;
typedef struct { u32 off, len; } Sec;
static Sec SX[2][6]; static Sec sTex[TEX_N], sIkon, sGl, sFo;       /* per bahasa: SOF STR BOF BRF ROF REC */
static u32 NW[2]; static Gl *GL; static Fo FO[F_N]; static u16 AS[F_N][95]; static Tex TX[TEX_N], TI;
static u32 *sof; static char *str; static int idx = -1;               /* daftar kata yang sedang dimuat: 0 = Inggris, 1 = Indonesia */
static u32 strcap, sofcap;

static int muat(int l) {
    if (idx == l) return 1;
    idx = -1; if (!dat_read(SX[l][0].off, sof, SX[l][0].len) || !dat_read(SX[l][1].off, str, SX[l][1].len)) return 0;
    idx = l; return 1;
}
static const char *kata(int i) { const char *p = str + sof[i >> 4]; for (int k = i & 15; k; k--) p += strlen(p) + 1; return p; }
static int bawah(const char *q, int n) {                              /* lema pertama >= q (n huruf) */
    int a = 0, b = NW[idx]; while (a < b) { int m = (a + b) / 2; if (strncmp(kata(m), q, n) < 0) a = m + 1; else b = m; } return a;
}
static int atas(const char *q, int n) { int a = 0, b = NW[idx]; while (a < b) { int m = (a + b) / 2; if (strncmp(kata(m), q, n) <= 0) a = m + 1; else b = m; } return a; }
static int cari_tepat(const char *q) { int i = bawah(q, 99); return i < (int)NW[idx] && !strcmp(kata(i), q) ? i : -1; }
/* baca satu potongan teks lewat tabel ofset di kartu */
static int blob(int l, int s, int i, char *o, int cap) {
    u32 f[2]; o[0] = 0; if (!dat_read(SX[l][s].off + i * 4u, f, 8)) return 0;
    int n = f[1] - f[0]; if (n > cap) n = cap; if (n <= 0 || !dat_read(SX[l][s + 1].off + f[0], o, n)) return 0; o[n - 1] = 0; return n;
}

/* ================= tema & simpanan ================= */
enum { C_BG, C_BG2, C_CARD, C_CARD2, C_TX, C_MU, C_LN, C_AC, C_ON, C_N, C_V, C_A, C_R, C_XX, C_WR, C_AF, C_NN };   /* C_AC aksen untuk teks, C_AF aksen untuk bidang */
#define NTEMA 6
#define GELAP 5
static const char *const NT[NTEMA] = {"Pastel mint", "Pastel langit", "Pastel lavender", "Pastel persik", "Pastel lemon", "Gelap"};
static const u32 PAL[NTEMA][C_NN] = {
    {HEX(0xE3F8EF), HEX(0xCFF0E6), HEX(0xFFFFFF), HEX(0xB9EADB), HEX(0x1F2A3C), HEX(0x5B687E), HEX(0xBFE3D8), HEX(0x14705F), HEX(0x1B2A33), HEX(0x3F57BD), HEX(0x14705F), HEX(0x8F5A06), HEX(0x6D42B4), HEX(0x1D6A97), HEX(0xA8472A), HEX(0x8CE0C8)},
    {HEX(0xE4F3FF), HEX(0xCFE6FC), HEX(0xFFFFFF), HEX(0xB8DCFA), HEX(0x1F2A3C), HEX(0x5B687E), HEX(0xBDD9F0), HEX(0x1F639C), HEX(0x1B2A33), HEX(0x3F57BD), HEX(0x14705F), HEX(0x8F5A06), HEX(0x6D42B4), HEX(0x1D6A97), HEX(0xA8472A), HEX(0x94CDF7)},
    {HEX(0xF1ECFF), HEX(0xE1D9FC), HEX(0xFFFFFF), HEX(0xD3C7FA), HEX(0x1F2A3C), HEX(0x5B687E), HEX(0xD5CBF1), HEX(0x5F43B0), HEX(0x1B2A33), HEX(0x3F57BD), HEX(0x14705F), HEX(0x8F5A06), HEX(0x6D42B4), HEX(0x1D6A97), HEX(0xA8472A), HEX(0xBEABF8)},
    {HEX(0xFFF1E3), HEX(0xFFE2CC), HEX(0xFFFFFF), HEX(0xFFD3B0), HEX(0x1F2A3C), HEX(0x5B687E), HEX(0xF2D5BD), HEX(0xA34E17), HEX(0x1B2A33), HEX(0x3F57BD), HEX(0x14705F), HEX(0x8F5A06), HEX(0x6D42B4), HEX(0x1D6A97), HEX(0xA8472A), HEX(0xFFBE8F)},
    {HEX(0xFFFAE0), HEX(0xFBF1BE), HEX(0xFFFFFF), HEX(0xF9E694), HEX(0x1F2A3C), HEX(0x5B687E), HEX(0xEADFA8), HEX(0x7A5D00), HEX(0x1B2A33), HEX(0x3F57BD), HEX(0x14705F), HEX(0x8F5A06), HEX(0x6D42B4), HEX(0x1D6A97), HEX(0xA8472A), HEX(0xFADC6A)},
    {HEX(0x151B26), HEX(0x0D1118), HEX(0x1D2532), HEX(0x2A3445), HEX(0xEEF2F8), HEX(0x93A0B4), HEX(0x2A3341), HEX(0x8FD8C6), HEX(0x0F2A25), HEX(0xA9BBF7), HEX(0x8FD8C6), HEX(0xF3CF8E), HEX(0xC9B2F2), HEX(0x9FD0EE), HEX(0xF0A78A), HEX(0x8FD8C6)}};
#define P(k) PAL[sv.tema][k]
#define KL 28
#define NHIS 40
#define NBM 200
typedef struct { u32 magic; u8 tema, aksen, oto, bhs, nhis, _; u16 nbm; char his[NHIS][KL], bm[NBM][KL]; u32 sum; } Save;
static Save sv; static int kotor;
static u32 sumsv(void) { u32 h = 2166136261u; const u8 *p = (const u8 *)&sv; for (u32 i = 0; i < sizeof sv - 4; i++) h = (h ^ p[i]) * 16777619u; return h; }
void app_flush(void) { if (kotor) { sv.sum = sumsv(); plat_save(&sv, sizeof sv); kotor = 0; } }
static int ada(char (*a)[KL], int n, const char *w) { for (int i = 0; i < n; i++) if (!strcmp(a[i], w)) return i; return -1; }
static void catat(const char *w) {
    if (strlen(w) >= KL) return;
    int i = ada(sv.his, sv.nhis, w); if (i == 0) return;
    if (i < 0) i = sv.nhis < NHIS ? sv.nhis++ : NHIS - 1;
    memmove(sv.his[1], sv.his[0], i * KL); memset(sv.his[0], 0, KL); strcpy(sv.his[0], w); kotor = 1;
}

/* campur warna c dengan putih, m/255 bagian putih */
static u32 muda(u32 c, int m) { u32 o = 0xff000000u; for (int i = 0; i < 24; i += 8) { int v = c >> i & 255; o |= (u32)(v + (255 - v) * m / 255) << i; } return o; }

/* isi pastel cerah tiap jenis kata (tema terang) */
static u32 pastel(int k) { switch (k) { case C_N: return HEX(0xB9C8FF); case C_V: return HEX(0x93E6CC); case C_A: return HEX(0xFFDC7A); case C_R: return HEX(0xD8C1FF); case C_XX: return HEX(0xA3DBFB); case C_WR: return HEX(0xFFB9A3); default: return HEX(0xCBD7E6); } }

/* ================= gambar ================= */
static int utf(const char **s) {
    const u8 *p = (const u8 *)*s; int c = *p++;
    if (c >= 0xE0 && p[0] && p[1]) { c = (c & 15) << 12 | (p[0] & 63) << 6 | (p[1] & 63); p += 2; } else if (c >= 0xC0 && p[0]) { c = (c & 31) << 6 | (p[0] & 63); p++; }
    *s = (const char *)p; return c;
}
static const Gl *glif(int f, int c) {
    if (c >= 32 && c < 127) { int k = AS[f][c - 32]; return k == 0xffff ? 0 : &GL[k]; }
    int a = FO[f].g0, b = a + FO[f].n; while (a < b) { int m = (a + b) / 2; if (GL[m].cp < c) a = m + 1; else b = m; }
    return a < FO[f].g0 + FO[f].n && GL[a].cp == c ? &GL[a] : 0;
}
static int lebar4(int f, const char *s, int n) { const char *e = s + n; int w = 0; while (s < e && *s) { const Gl *g = glif(f, utf(&s)); if (g) w += g->adv; } return w; }
static int lebar(int f, const char *s, int n) { return (lebar4(f, s, n) + 3) / 4; }
#define LB(f, s) lebar(f, s, 9999)
static int teks(int f, int x, int y, u32 c, const char *s, int n) {   /* y = garis dasar */
    const char *e = s + n; int w = x * 4;
    while (s < e && *s) { const Gl *g = glif(f, utf(&s)); if (!g) continue; if (g->h) px_spr(&TX[g->pg], g->x, g->y, g->w, g->h, ((w + 2) >> 2) + g->l, y - g->t, c); w += g->adv; }
    return (w + 3) / 4;
}
#define TS(f, x, y, c, s) teks(f, x, y, c, s, 9999)
/* potong dengan elipsis supaya muat */
static int tekspot(int f, int x, int y, u32 c, const char *s, int maks) {
    if (LB(f, s) <= maks) return TS(f, x, y, c, s);
    const char *p = s, *q = s; int w = 0, el = LB(f, "…"); while (*p) { const char *r = p; const Gl *g = glif(f, utf(&r)); if (g) w += g->adv; if ((w + 3) / 4 + el > maks) break; p = r; } q = p; while (q > s && q[-1] == ' ') q--;
    x = teks(f, x, y, c, s, q - s); return TS(f, x, y, c, "…");
}
static void ikon(int i, int x, int y, u32 c) { const unsigned char *r = IC_R[i]; px_spr(&TI, r[0], r[1], r[2], r[3], x, y, c); }
static void kotak(int x, int y, int w, int h, int r, u32 c) {
    static const u8 RR[5] = {3, 4, 6, 8, 11}; int k = 4; while (k > 0 && (RR[k] > r || RR[k] * 2 > h || RR[k] * 2 > w)) k--;
    r = RR[k]; const unsigned char *q = IC_R[IC_D3 + k];
    px_spr(&TI, q[0], q[1], r, r, x, y, c); px_spr(&TI, q[0] + r, q[1], r, r, x + w - r, y, c); px_spr(&TI, q[0], q[1] + r, r, r, x, y + h - r, c); px_spr(&TI, q[0] + r, q[1] + r, r, r, x + w - r, y + h - r, c);
    px_rect(x + r, y, w - 2 * r, r, c); px_rect(x, y + r, w, h - 2 * r, c); px_rect(x + r, y + h - r, w - 2 * r, r, c);
}
static void latar(void) { px_grad(0, 0, SW, SH, P(C_BG), P(C_BG2)); }
/* baris petunjuk tombol di bawah: pasangan ikon (atau 0) + teks */
typedef struct { int ic; const char *t; } Hint;
static void petunjuk(const Hint *h, int n) {
    px_rect(0, 254, SW, 18, P(C_BG2)); px_rect(0, 253, SW, 1, P(C_LN)); int x = 12;
    for (int i = 0; i < n; i++) {
        if (h[i].ic > 0) { ikon(h[i].ic, x, 256, P(C_AC)); x += 18; }
        else { const char *t = h[i].ic == -1 ? "L" : h[i].ic == -2 ? "R" : h[i].ic == -3 ? "START" : h[i].ic == -4 ? "SELECT" : h[i].ic == -5 ? "L R" : "ANALOG"; int w = LB(F_R11, t) + 8; kotak(x, 257, w, 13, 4, P(C_CARD2)); TS(F_R11, x + 4, 267, P(C_AC), t); x += w + 4; }
        x = TS(F_R11, x, 267, P(C_MU), h[i].t) + 12;
    }
}
#define HINT(...) do { static const Hint h_[] = {__VA_ARGS__}; petunjuk(h_, sizeof h_ / sizeof *h_); } while (0)

/* ================= keadaan ================= */
enum { L_CARI, L_KATA, L_MENU, L_DAFTAR, L_PANDUAN, L_TENTANG };
static int layar, kembali; static char pesan[48]; static int tpesan;
static void toast(const char *s) { snprintf(pesan, sizeof pesan, "%s", s); tpesan = 100; }

/* ----- pencarian ----- */
static char qry[KL]; static int nq; static int ky, kx, fokus;          /* fokus: 0 papan tik, 1 daftar */
static int hlo, hhi, nsar, sar[7], hsel, htop, mode;                   /* mode 0 rentang, 1 saran ejaan, 2 riwayat */
static char br[7][112]; static int brk[7];
static const char *const KB[2][3] = {{"qwertyuiop", "asdfghjkl-", "zxcvbnm'_<"}, {"qwertyuiop", "asdfghjkl-", "zxcvbnm'_<"}};
static u32 hidup;                                                     /* bit huruf yang masih punya kelanjutan */
static int nh(void) { return mode == 0 ? hhi - hlo : mode == 1 ? nsar : sv.nhis; }
static int hid(int k) { return mode == 0 ? hlo + k : mode == 1 ? sar[k] : cari_tepat(sv.his[k]); }
static int jarak(const char *a, int n, const char *b, int m, int maks) {   /* jarak ejaan, huruf tertukar dihitung satu */
    u8 d[3][KL + 1]; if (n >= KL || m >= KL) return 99;
    for (int j = 0; j <= m; j++) d[0][j] = j;
    for (int i = 1; i <= n; i++) {
        u8 *c = d[i % 3], *p = d[(i + 2) % 3], *pp = d[(i + 1) % 3]; int lo = 99; c[0] = i;
        for (int j = 1; j <= m; j++) { int v = p[j - 1] + (a[i - 1] != b[j - 1]); if (p[j] + 1 < v) v = p[j] + 1; if (c[j - 1] + 1 < v) v = c[j - 1] + 1; if (i > 1 && j > 1 && a[i - 1] == b[j - 2] && a[i - 2] == b[j - 1] && pp[j - 2] + 1 < v) v = pp[j - 2] + 1; c[j] = v; if (v < lo) lo = v; }
        if (lo > maks) return 99;
    }
    return d[n % 3][m];
}
static void tambah(int i) { if (i < 0 || nsar >= 7) return; for (int k = 0; k < nsar; k++) if (sar[k] == i) return; sar[nsar++] = i; }
static void coba(int n, const char *akh) { char b[KL + 4]; if (n < 2) return; memcpy(b, qry, n); strcpy(b + n, akh); tambah(cari_tepat(b)); }
static int ujung(const char *e) { int n = strlen(e); return nq > n + 1 && !strcmp(qry + nq - n, e); }
static void cari(void) {
    for (int i = 0; i < 7; i++) brk[i] = -1;
    hsel = htop = 0; nsar = 0; hidup = ~0u;
    if (!nq) { if (idx == 0 && sv.nhis) mode = 2; else { mode = 0; hlo = 0; hhi = NW[idx]; } return; }
    mode = 0; hlo = bawah(qry, nq); hhi = atas(qry, nq);
    hidup = 0; if (nq < KL - 2) { char b[KL + 2]; memcpy(b, qry, nq); for (int c = 0; c < 29; c++) { b[nq] = c < 26 ? 'a' + c : c == 26 ? '-' : c == 27 ? '\'' : ' '; int i = bawah(b, nq + 1); if (i < (int)NW[idx] && !strncmp(kata(i), b, nq + 1)) hidup |= 1u << c; } }
    if (hhi > hlo) return;
    mode = 1;
    if (idx == 0) {   /* bentuk berimbuhan: studies -> study, stopped -> stop */
        if (ujung("ies") || ujung("ied")) coba(nq - 3, "y");
        if (ujung("ier")) coba(nq - 3, "y");
        if (ujung("iest")) coba(nq - 4, "y");
        if (ujung("ily")) coba(nq - 3, "y");
        if (ujung("es")) { coba(nq - 1, ""); coba(nq - 2, ""); }
        if (ujung("s")) coba(nq - 1, "");
        static const char *const A[] = {"ing", "ed", "er", "est"};
        for (int k = 0; k < 4; k++) if (ujung(A[k])) { int n = nq - strlen(A[k]); coba(n, ""); coba(n, "e"); if (n > 2 && qry[n - 1] == qry[n - 2]) coba(n - 1, ""); }
        if (ujung("ly")) { coba(nq - 2, ""); coba(nq - 1, "e"); }
        if (ujung("ness") || ujung("ment")) coba(nq - 4, "");
    } else {          /* imbuhan bahasa Indonesia sederhana */
        static const char *const S[] = {"nya", "lah", "kah", "kan", "an", "i"};
        for (int k = 0; k < 6; k++) if (ujung(S[k])) coba(nq - strlen(S[k]), "");
        char s0[KL]; strcpy(s0, qry); int n0 = nq;
        static const char *const D[] = {"meng", "meny", "mem", "men", "me", "ber", "ter", "di", "ke", "se", "peng", "pem", "pen", "pe"};
        for (int k = 0; k < 14; k++) { int n = strlen(D[k]); if (n0 > n + 2 && !strncmp(s0, D[k], n)) { strcpy(qry, s0 + n); nq = n0 - n; coba(nq, ""); if (ujung("kan")) coba(nq - 3, ""); if (ujung("i")) coba(nq - 1, ""); } }
        strcpy(qry, s0); nq = n0;
    }
    if (nsar < 7 && nq > 2) {   /* salah ketik: satu lalu dua huruf beda */
        int mk = nq > 5 ? 2 : 1;
        for (int d = 1; d <= mk && nsar < 7; d++) { const char *p = str; for (u32 i = 0; i < NW[idx] && nsar < 7; i++) { int m = strlen(p), s = m - nq; if (s <= d && s >= -d && (p[0] == qry[0] || p[1] == qry[1]) && jarak(qry, nq, p, m, d) == d) tambah(i); p += m + 1; } }
    }
    if (!nsar) for (int n = nq - 1; n > 0; n--) { int i = bawah(qry, n); if (i < (int)NW[idx] && !strncmp(kata(i), qry, n)) { for (int k = 0; k < 7 && i + k < (int)NW[idx]; k++) tambah(i + k); break; } }
}
static void ringkas(int row, int i) { if (brk[row] == i) return; brk[row] = i; if (i < 0) br[row][0] = 0; else blob(idx, 2, i, br[row], sizeof br[row]); }

/* ----- halaman kata ----- */
#define RB 4096
static char rec[RB], judul[KL * 2]; static int rid, rl;                  /* rl: 0 Inggris, 1 Indonesia */
static char *ln[96]; static int nln; static int tab; static const char *const TAB[4] = {"Arti", "Tesaurus", "Kolokasi", "Pelafalan"};
enum { I_TEKS, I_PIL, I_CHIP, I_KARTU, I_BARIS, I_DENGAR, I_GARIS };
typedef struct { u8 k, f, c, c2; s16 x, y, w, h; const char *s, *g; u16 n, gn; } It;
#define MI 420
static It it[MI]; static int ni, tinggi, sel; static int gy, gt; static char tmp[1400]; static int ntmp;
static struct { char w[KL]; u8 l, tab; s16 sel, gt; } tum[24]; static int nt;
static int ganda;                                                      /* ada beberapa lafal menurut jenis kata */

static It *item(int k, int f, int c, int x, int y, const char *s, int n) {
    if (ni >= MI) return &it[MI - 1]; It *t = &it[ni++]; memset(t, 0, sizeof *t); t->k = k; t->f = f; t->c = c; t->x = x; t->y = y; t->s = s; t->n = n; return t;
}
static const char *simpan(const char *s) { int n = strlen(s) + 1; if (ntmp + n > (int)sizeof tmp) return ""; char *p = tmp + ntmp; memcpy(p, s, n); ntmp += n; return p; }
/* bungkus paragraf; mengembalikan y berikutnya */
static int para(int f, int c, int x, int y, int w, int lh, const char *s, int n) {
    const char *e = s + strnlen(s, n); int asc = FO[f].asc;
    while (s < e) {
        const char *p = s, *br_ = 0; int acc = 0;
        while (p < e) { const char *r = p; int ch = utf(&r); const Gl *g = glif(f, ch); if (g) acc += g->adv; if (ch == ' ') br_ = p; if (acc > w * 4 && p > s) break; p = r; }
        const char *z = p >= e ? e : br_ && br_ > s ? br_ : p;
        item(I_TEKS, f, c, x, y + asc, s, z - s); y += lh; s = z; while (s < e && *s == ' ') s++;
    }
    return y;
}
static const char *jenis(int p) { return p == 'n' ? "kata benda" : p == 'v' ? "kata kerja" : p == 'a' ? "kata sifat" : p == 'r' ? "kata keterangan" : "lain-lain"; }
static int warna(int p) { return p == 'n' ? C_N : p == 'v' ? C_V : p == 'a' ? C_A : p == 'r' ? C_R : C_XX; }
static int fld(const char *s, int k, int *n) { const char *a = s; while (k--) { a = strchr(a, '\t'); if (!a) { *n = 0; return 0; } a++; } const char *b = strchr(a, '\t'); *n = b ? b - a : (int)strlen(a); return a - s; }
#define FL(v, s, k) int v##n; const char *v = (s) + fld(s, k, &v##n)
static int pil(int x, int y, const char *s, int c) { int w = LB(F_R11, s) + 14; It *t = item(I_PIL, F_R11, c, x, y, s, strlen(s)); t->w = w; t->h = 16; return x + w; }
/* deretan chip; pemisah koma atau titik koma, "frasa|kata" */
static int chips(int c, int x0, int y, const char *s, int n, char sep, const char *hw) {
    const char *e = s + n; int x = x0, hl = strlen(hw);
    while (s < e) {
        const char *q = s; while (q < e && *q != sep) q++;
        const char *b = s; while (b < q && *b != '|') b++;
        int w = lebar(F_R13, s, b - s) + 16; if (x + w > SW - 16 && x > x0) { x = x0; y += 23; }
        It *t = item(I_CHIP, F_R13, c, x, y, s, b - s); t->w = w; t->h = 20; t->g = b < q ? b + 1 : s; t->gn = b < q ? q - b - 1 : b - s; (void)hl;
        x += w + 5; s = q + 1;
    }
    return y + 23;
}
static void susun_arti(void) {
    int y = 4, p0 = 0, no = 0;
    if (nln && ln[0][0] == 'K' && ln[0][1] == '0') { y = para(F_R11, C_WR, 14, y, 450, 14, "≈ Terjemahan otomatis dari sumber terbuka, belum diperiksa.", 99) + 4; }
    for (int i = 0; i < nln; i++) if (ln[i][0] == 'F') { int x = pil(14, y, "bentuk", C_MU); item(I_TEKS, F_R13, C_TX, x + 8, y + 12, ln[i] + 1, strlen(ln[i] + 1)); y += 22; }
    for (int i = 0; i < nln; i++) if (ln[i][0] == 'T') {
        int p = ln[i][1]; pil(14, y, jenis(p), warna(p)); y += 20;
        FL(g, ln[i], 1); y = para(F_R16, C_TX, 14, y, 450, 21, g, gn) + 4; no = 0;
        for (int j = 0; j < nln; j++) if (ln[j][0] == 'D' && ln[j][1] == p) {
            int seen = 0; for (int k = 0; k < i; k++) if (ln[k][0] == 'T' && ln[k][1] == p) seen = 1;
            if (seen) break;
            char b[8]; snprintf(b, 8, "%d", ++no); const char *nb = simpan(b); item(I_TEKS, F_R11, warna(p), 16, y + 11, nb, strlen(nb));
            FL(d, ln[j], 1); FL(x, ln[j], 2); y = para(F_R13, C_TX, 30, y, 434, 16, d, dn); if (xn) { y = para(F_R11, C_MU, 30, y + 1, 424, 14, x, xn); } y += 4;
        }
        y += 6; p0 = p;
    }
    (void)p0; tinggi = y;
}
static void susun_tes(void) {
    int y = 4, n = 0; static const char *K[] = {"SINONIM", "LAWAN", "TERKAIT"};
    for (int i = 0; i < nln; i++) if (ln[i][0] == 'S') {
        int p = ln[i][1]; FL(d, ln[i], 1); int x = pil(14, y, p == 'n' ? "n" : p == 'v' ? "v" : p == 'a' ? "adj" : "adv", warna(p));
        y = para(F_R11, C_MU, x + 7, y + 1, SW - 16 - x - 7, 14, d, dn) + 5; n++;
        for (int k = 0; k < 3; k++) { FL(s, ln[i], 2 + k); if (!sn) continue; item(I_TEKS, F_R11, k == 1 ? C_WR : C_MU, 14, y + 14, K[k], 99); y = chips(k == 1 ? C_WR : k == 2 ? C_MU : warna(p), 72, y, s, sn, ',', judul); }
        y += 7;
    }
    if (!n) y = para(F_R13, C_MU, 14, 14, 440, 18, "Belum ada sinonim untuk kata ini.", 99);
    tinggi = y;
}
static void susun_kol(void) {
    static const struct { char k; const char *t; int c; } K[] = {{'1', "kata sifat + ~", C_A}, {'2', "kata kerja + ~", C_V}, {'3', "~ + kata kerja", C_V}, {'4', "~ + kata benda", C_N}, {'5', "kata benda + ~", C_N}, {'6', "~ + kata depan", C_XX}, {'7', "~ + kata benda", C_N}, {'8', "~ & kata keterangan", C_R}, {'9', "~ + kata depan", C_XX}, {'A', "~ + kata benda", C_N}, {'B', "kata keterangan + ~", C_R}, {'C', "~ + kata depan", C_XX}, {'D', "~ + kata sifat", C_A}, {'E', "~ & kata kerja", C_V}};
    int y = 4, n = 0;
    for (int i = 0; i < nln; i++) if (ln[i][0] == 'C') for (unsigned k = 0; k < sizeof K / sizeof *K; k++) if (K[k].k == ln[i][1]) {
        char b[96]; const char *t = strchr(K[k].t, '~'); int p = K[k].k <= '6' ? 'n' : K[k].k <= '9' ? 'v' : K[k].k <= 'C' ? 'a' : 'r';
        snprintf(b, 96, "%.*s%s%s", (int)(t - K[k].t), K[k].t, judul, t + 1); const char *s = simpan(b);
        int x = pil(14, y, p == 'n' ? "n" : p == 'v' ? "v" : p == 'a' ? "adj" : "adv", warna(p)); item(I_TEKS, F_R11, C_MU, x + 7, y + 12, s, strlen(s)); y += 20;
        FL(c, ln[i], 1); y = chips(K[k].c, 14, y, c, cn, ';', judul) + 6; n++;
    }
    if (!n) y = para(F_R13, C_MU, 14, 14, 440, 18, strchr(judul, ' ') ? "Frasa ini sudah berupa gabungan kata. Lihat kolokasi pada kata intinya." : "Belum ada data kolokasi untuk kata ini.", 99);
    tinggi = y;
}
static int mulai(const char *a, const char *b) { return !strncmp(a, b, strlen(b)); }
static void susun_laf(void) {
    int y = 4, nl = 0; char seen[NBN]; memset(seen, 0, sizeof seen);
    for (int a = 0; a < 2; a++) {
        int us = a ? !sv.aksen : sv.aksen;
        for (int i = 0; i < nln; i++) if (ln[i][0] == (us ? 'M' : 'U')) {
            It *t = item(I_DENGAR, 0, us ? C_N : C_V, 14, y, us ? "US" : "UK", 2); t->w = 452; t->h = 30; t->gn = us; t->n = i;
            y += 34; nl++;
        }
    }
    y += 4; item(I_TEKS, F_R11, C_AC, 14, y + 11, "BUNYI DALAM KATA INI", 99); y += 18;
    for (int i = 0; i < nln; i++) if (ln[i][0] == (sv.aksen ? 'M' : 'U')) {
        FL(p, ln[i], 1); const char *s = p, *e = p + pn;
        while (s < e) {
            int bk = -1, bl = 0; for (int k = 0; k < NBN; k++) { int z = strlen(BN[k].s); if (z > bl && s + z <= e && mulai(s, BN[k].s)) bk = k, bl = z; }
            if (bk < 0) { utf(&s); continue; }
            s += bl; if (seen[bk]) continue; seen[bk] = 1;
            /* hanya bunyi yang sering keliru bagi penutur Indonesia */
            if (strchr("wh", BN[bk].s[0]) && !BN[bk].s[1]) continue;
            It *t = item(I_KARTU, F_R16, C_AC, 14, y, BN[bk].s, bl); t->w = 34; t->h = 20; item(I_TEKS, F_B13, C_TX, 56, y + 14, BN[bk].b, 9); y = para(F_R13, C_MU, 92, y + 1, 374, 16, BN[bk].t, 999) + 6;
        }
    }
    y = para(F_R11, C_MU, 14, y + 2, 450, 14, BTIP[0], 999) + 4; tinggi = y;
}
static void susun_id(void) {
    int y = 4; for (int i = 0; i < nln; i++) if (ln[i][0] == 'W') { It *t = item(I_BARIS, 0, 0, 10, y, ln[i], strlen(ln[i])); t->w = 460; t->h = 24; t->g = ln[i] + 1; char *e = strchr(ln[i], '\t'); t->gn = e ? e - ln[i] - 1 : 0; y += 26; }
    tinggi = y;
}
static int atasan(void) { return rl ? 46 : 80; }
static int pilih(int k) { return it[k].k == I_CHIP || it[k].k == I_BARIS || it[k].k == I_DENGAR; }
static void susun(void) {
    ni = ntmp = 0; tinggi = 0; if (rl) susun_id(); else if (tab == 0) susun_arti(); else if (tab == 1) susun_tes(); else if (tab == 2) susun_kol(); else susun_laf();
    sel = -1; for (int i = 0; i < ni; i++) if (pilih(i)) { sel = i; break; }
    gy = gt = 0;
}
static int maksg(void) { int v = 253 - atasan(), m = tinggi + 6 - v; return m > 0 ? m : 0; }
static int buka_id(int l, int i, int cat) {
    if (!muat(l) || i < 0 || i >= (int)NW[l]) return 0;
    snprintf(judul, sizeof judul, "%s", kata(i));
    if (!blob(l, 4, i, rec, RB)) { toast("Gagal membaca kartu. Coba lagi."); return 0; }
    if (rec[0] == '@') { char b[KL], f[KL]; snprintf(b, KL, "%s", rec + 1); snprintf(f, KL, "%s", judul); int j = cari_tepat(b); if (j < 0) return 0; if (!buka_id(l, j, cat)) return 0; char m[48]; snprintf(m, 48, "%.18s adalah bentuk dari %.18s", f, b); toast(m); return 1; }
    rid = i; rl = l; nln = 0; for (char *p = rec; nln < 96;) { ln[nln++] = p; p = strchr(p, '\n'); if (!p) break; *p++ = 0; }
    if (l) tab = 0;
    ganda = 0; if (cat && !l) catat(judul); susun(); layar = L_KATA; return 1;
}
static int suara_id(int us, int baris) { FL(q, ln[baris], 3); int v = 0; for (int i = 0; i < qn; i++) v = v * 10 + q[i] - '0'; (void)us; return qn ? v : rid; }
static void bunyikan(int us, int baris) {
    if (rl) return;
    if (!aud_ada(us)) { toast(us ? "Berkas suara_us.dat belum dipasang." : "Berkas suara_uk.dat belum dipasang."); return; }
    if (baris < 0) for (int i = 0; i < nln; i++) if (ln[i][0] == (us ? 'M' : 'U')) { baris = i; break; }
    aud_kata(us, baris < 0 ? rid : suara_id(us, baris));
}
static void buka(int l, int i) { if (buka_id(l, i, 1) && sv.oto && !rl && aud_ada(sv.aksen)) bunyikan(sv.aksen, -1); }
static void dorong(void) { if (nt == 24) memmove(tum, tum + 1, sizeof tum[0] * 23), nt--; snprintf(tum[nt].w, KL, "%.27s", judul); tum[nt].l = rl; tum[nt].tab = tab; tum[nt].sel = sel; tum[nt].gt = gt; nt++; }
static void mundur(void) {
    if (!nt) { layar = kembali; muat(sv.bhs); if (layar == L_CARI) { int s = hsel, t = htop, m = mode; if (!nq) { cari(); } else { for (int i = 0; i < 7; i++) brk[i] = -1; hsel = s; htop = t; mode = m; } } return; }
    nt--; if (!muat(tum[nt].l)) return;
    int s = tum[nt].sel, g = tum[nt].gt, t = tum[nt].tab, i = cari_tepat(tum[nt].w); tab = t;
    if (buka_id(tum[nt].l, i, 0)) { if (s < ni) sel = s; gt = gy = g; }
}
/* arti singkat kata yang disorot, dibaca sekali saat sorotan pindah */
static char int_[112], intk[KL]; static int inti;
static void intip(void) {
    if (layar != L_KATA || rl || sel < 0 || it[sel].k != I_CHIP) { intk[0] = 0; int_[0] = 0; inti = -1; return; }
    char b[KL]; int n = it[sel].gn < KL - 1 ? it[sel].gn : KL - 1; memcpy(b, it[sel].g, n); b[n] = 0; if (!strcmp(b, intk)) return;
    strcpy(intk, b); inti = cari_tepat(b); int_[0] = 0; if (inti >= 0) blob(0, 2, inti, int_, sizeof int_);
}

/* ----- menu, daftar ----- */
static const char *const MN[] = {"Kata tersimpan", "Riwayat", "Kata acak", "Panduan pelafalan", "Aksen utama", "Putar suara otomatis", "Tema", "Tentang"};
static const int MI_[] = {IC_TANDA, IC_JAM, IC_DADU, IC_SUARA, IC_BUKU, IC_SUARA, IC_TEMA, IC_INFO};
static int msel, dsel, dtop, dmode; static int psel; static char dbr[9][112]; static int dbk[9];
static int ndaf(void) { return dmode ? sv.nhis : sv.nbm; }
static const char *dkata(int i) { return dmode ? sv.his[i] : sv.bm[sv.nbm - 1 - i]; }
static void buka_daftar(int m) { dmode = m; dsel = dtop = 0; for (int i = 0; i < 9; i++) dbk[i] = -1; muat(0); layar = L_DAFTAR; }
static void acak(void) { if (!muat(0)) return; u32 r = plat_seed(); for (int k = 0; k < 60; k++) { r = r * 1664525u + 1013904223u; int i = (r >> 8) % NW[0]; char b[112]; blob(0, 2, i, b, 112); if (b[0] && (u8)b[0] < 128) { nt = 0; kembali = L_CARI; tab = 0; buka(0, i); return; } } }
static int hari = -1; static char hbr[112];
static void kata_hari(void) { u32 r = (u32)plat_hari() * 2654435761u; for (int k = 0; k < 80; k++) { r = r * 1664525u + 1013904223u; int i = (r >> 8) % NW[0]; if (strchr(kata(i), ' ') || strlen(kata(i)) < 6) continue; blob(0, 2, i, hbr, 112); if ((u8)hbr[0] < 128 && hbr[0]) { hari = i; return; } } }

/* ================= masukan ================= */
static u32 lama, ulang; static int tahan;
static int anim, segar = 3;
static int huruf(int y, int x) { return KB[0][y][x]; }
static int boleh(int c) { int b = c >= 'a' && c <= 'z' ? c - 'a' : c == '-' ? 26 : c == '\'' ? 27 : c == '_' ? 28 : -1; return b < 0 || (hidup >> b & 1); }
static void hapus(void) { if (nq) { qry[--nq] = 0; cari(); } }
static void geser_h(int d) { int n = nh(); if (!n) return; hsel += d; if (hsel < 0) hsel = 0; if (hsel >= n) hsel = n - 1; if (hsel < htop) htop = hsel; if (hsel > htop + 5) htop = hsel - 5; }
static void buka_hasil(void) { if (!nq && fokus == 0 && mode == 2 && 0) return; if (hsel < nh()) { int i = hid(hsel); if (i >= 0) { nt = 0; kembali = L_CARI; tab = 0; buka(idx, i); } } }
static void u_cari(u32 t, u32 r) {
    if (t & K_START) { layar = L_MENU; return; }
    if (t & K_SELECT) { sv.bhs ^= 1; kotor = 1; if (!muat(sv.bhs)) toast("Gagal membaca kartu."); nq = 0; qry[0] = 0; cari(); return; }
    if (r & K_L) geser_h(-1);
    if (t & K_R) { buka_hasil(); return; }
    if (t & K_T) { fokus ^= 1; return; }
    if (r & K_S) hapus();
    if (fokus) {
        if (r & K_UP) { if (!hsel) fokus = 0; geser_h(-1); }
        if (r & K_DOWN) geser_h(1);
        if (r & K_LEFT) geser_h(-6);
        if (r & K_RIGHT) geser_h(6);
        if (t & K_X) { buka_hasil(); return; }
        if (t & K_O) fokus = 0;
    } else {
        if (r & K_LEFT) kx = (kx + 9) % 10;
        if (r & K_RIGHT) kx = (kx + 1) % 10;
        if (r & K_UP) ky = (ky + 2) % 3;
        if (r & K_DOWN) ky = (ky + 1) % 3;
        if (r & K_X) { int c = huruf(ky, kx); if (c == '<') hapus(); else if (nq < KL - 3) { if (c == '_') { if (nq && qry[nq - 1] != ' ') qry[nq++] = ' '; } else qry[nq++] = c; qry[nq] = 0; cari(); } }
        if (t & K_O && nq) { nq = 0; qry[0] = 0; cari(); }
    }
}
static void pindah(int d) {                                            /* gerak sorotan chip: 1 kanan, -1 kiri, 2 bawah, -2 atas */
    if (sel < 0) return; int b = -1;
    if (d == 1 || d == -1) { for (int i = sel + d; i >= 0 && i < ni; i += d) if (pilih(i)) { b = i; break; } }
    else { int cx = it[sel].x + it[sel].w / 2, best = 1 << 30; for (int i = 0; i < ni; i++) if (pilih(i)) { int dy = it[i].y - it[sel].y; if (d > 0 ? dy <= 0 : dy >= 0) continue; if (dy < 0) dy = -dy; int dx = it[i].x + it[i].w / 2 - cx; if (dx < 0) dx = -dx; int s = dy * 1000 + dx; if (s < best) best = s, b = i; } }
    if (b >= 0) sel = b; else { if (d == 2) gt = maksg(); if (d == -2) gt = 0; return; }
    int v = 253 - atasan(), a = it[sel].y, h = it[sel].h; if (a - 24 < gt) gt = a - 24; if (a + h + 10 > gt + v) gt = a + h + 10 - v; if (gt < 0) gt = 0; if (gt > maksg()) gt = maksg();
}
static void u_kata(u32 t, u32 r, int ay) {
    if (t & K_O) { mundur(); return; }
    if (t & K_START) { layar = L_CARI; muat(sv.bhs); fokus = 0; nt = 0; cari(); return; }
    if (rl) {
        if (r & K_UP) pindah(-2);
        if (r & K_DOWN) pindah(2);
        if (t & K_X && sel >= 0) { char b[KL]; int n = it[sel].gn < KL - 1 ? it[sel].gn : KL - 1; memcpy(b, it[sel].g, n); b[n] = 0; dorong(); if (muat(0)) { tab = 0; buka(0, cari_tepat(b)); } }
        return;
    }
    if (t & (K_L | K_R)) { tab = (tab + (t & K_R ? 1 : 3)) % 4; susun(); }
    if (t & K_S) bunyikan(sv.aksen, -1);
    if (t & K_SELECT) { sv.aksen ^= 1; kotor = 1; if (tab == 3) susun(); if (aud_ada(sv.aksen)) bunyikan(sv.aksen, -1); }
    if (t & K_T) {
        int i = ada(sv.bm, sv.nbm, judul); kotor = 1;
        if (i >= 0) { memmove(sv.bm[i], sv.bm[i + 1], (sv.nbm - 1 - i) * KL); sv.nbm--; toast("Dihapus dari kata tersimpan"); }
        else if (sv.nbm >= NBM) toast("Daftar tersimpan penuh (200 kata)"); else { memset(sv.bm[sv.nbm], 0, KL); strncpy(sv.bm[sv.nbm++], judul, KL - 1); toast("Disimpan"); }
    }
    if (tab == 0) { if (r & K_UP) gt -= 34; if (r & K_DOWN) gt += 34; }
    else { if (r & K_UP) pindah(-2); if (r & K_DOWN) pindah(2); if (r & K_LEFT) pindah(-1); if (r & K_RIGHT) pindah(1); }
    if (t & K_X && sel >= 0) {
        if (it[sel].k == I_DENGAR) bunyikan(it[sel].gn, it[sel].n);
        else if (it[sel].k == I_CHIP) { intip(); if (inti >= 0) { if (inti != rid) { dorong(); int k = tab; tab = k == 2 ? 0 : k; buka(0, inti); } } else toast("Kata ini belum ada di kamus"); }
    }
    (void)ay; int m = maksg(); if (gt < 0) gt = 0; if (gt > m) gt = m;
}
static void u_menu(u32 t, u32 r) {
    int n = 8; if (r & K_UP) msel = (msel + n - 1) % n;
    if (r & K_DOWN) msel = (msel + 1) % n;
    if (t & (K_O | K_START)) { layar = L_CARI; muat(sv.bhs); cari(); return; }
    if (t & (K_X | K_LEFT | K_RIGHT)) {
        if (msel == 4) sv.aksen ^= 1, kotor = 1; else if (msel == 5) sv.oto ^= 1, kotor = 1; else if (msel == 6) sv.tema = (sv.tema + (t & K_LEFT ? NTEMA - 1 : 1)) % NTEMA, kotor = 1;
        else if (t & K_X) { if (msel == 0) buka_daftar(0); if (msel == 1) buka_daftar(1); if (msel == 2) acak(); if (msel == 3) layar = L_PANDUAN, psel = 0; if (msel == 7) layar = L_TENTANG; }
    }
}
static void u_daftar(u32 t, u32 r) {
    int n = ndaf(); if (t & K_O) { layar = L_MENU; return; }
    if (t & K_START) { layar = L_CARI; muat(sv.bhs); cari(); return; }
    if (!n) return;
    if (r & K_UP) dsel--;
    if (r & K_DOWN) dsel++;
    if (r & (K_L | K_LEFT)) dsel -= 8;
    if (r & (K_R | K_RIGHT)) dsel += 8;
    if (dsel < 0) dsel = 0; if (dsel >= n) dsel = n - 1;
    if (t & K_T) { if (dmode) { memmove(sv.his[dsel], sv.his[dsel + 1], (sv.nhis - 1 - dsel) * KL); sv.nhis--; } else { int i = sv.nbm - 1 - dsel; memmove(sv.bm[i], sv.bm[i + 1], (sv.nbm - 1 - i) * KL); sv.nbm--; } kotor = 1; for (int i = 0; i < 9; i++) dbk[i] = -1; if (dsel && dsel >= ndaf()) dsel--; if (dtop > dsel) dtop = dsel; return; }
    if (dsel < dtop) dtop = dsel; if (dsel > dtop + 7) dtop = dsel - 7;
    if (t & K_X) { nt = 0; kembali = L_DAFTAR; tab = 0; if (muat(0)) buka(0, cari_tepat(dkata(dsel))); for (int i = 0; i < 9; i++) dbk[i] = -1; }
}
#define PBR 4
static void u_panduan(u32 t, u32 r) {
    if (t & K_O) { layar = L_MENU; return; }
    if (r & K_UP) psel--;
    if (r & K_DOWN) psel++;
    if (r & (K_L | K_LEFT)) psel -= PBR;
    if (r & (K_R | K_RIGHT)) psel += PBR;
    if (psel < 0) psel = 0; if (psel >= NBN + NBTIP) psel = NBN + NBTIP - 1;
    if (t & K_SELECT) sv.aksen ^= 1, kotor = 1;
    if (t & (K_X | K_S) && psel < NBN) { if (!aud_ada(sv.aksen)) toast("Berkas suara belum dipasang."); else if (muat(0)) { int i = cari_tepat(BN[psel].c); if (i >= 0) aud_kata(sv.aksen, i); } }
}
int app_update(u32 h, int ax, int ay) {
    u32 arah = h; if (ay < -70) arah |= K_UP; if (ay > 70) arah |= K_DOWN; if (ax < -70) arah |= K_LEFT; if (ax > 70) arah |= K_RIGHT;
    int analog = (arah ^ h) != 0; if (layar == L_CARI && !fokus && analog) { static int ta; if (ta-- <= 0) { geser_h(ay < -70 ? -1 : ay > 70 ? 1 : 0); ta = 7; segar = 2; } arah = h; }
    u32 t = arah & ~lama, r = t; if (arah == lama && arah) { if (++tahan > 18 && tahan % 4 == 0) r = arah & (K_UP | K_DOWN | K_LEFT | K_RIGHT | K_S | K_L | K_R); if (layar == L_CARI) { if (r & K_R) r &= ~K_R; } } else tahan = 0;
    lama = arah; (void)ulang;
    if (layar == L_KATA && tab != 0) r &= ~(tahan ? (K_L | K_R) : 0);
    if (t | r) {
        int l0 = layar; if (layar == L_CARI) u_cari(t, r); else if (layar == L_KATA) u_kata(t, r, ay); else if (layar == L_MENU) u_menu(t, r); else if (layar == L_DAFTAR) u_daftar(t, r); else if (layar == L_PANDUAN) u_panduan(t, r); else if (t & (K_O | K_X | K_START)) layar = L_MENU;
        intip(); segar = 2; if (l0 != layar) app_flush();
    }
    if (gy != gt && layar == L_KATA) { int d = gt - gy; gy += d / 4 ? d / 4 : d > 0 ? 1 : -1; if (d < 3 && d > -3) gy = gt; segar = 2; }
    if (tpesan && !--tpesan) segar = 2;
    if (aud_kosong()) toast("Suara untuk kata ini belum tersedia."), segar = 2;
    static int sb; int b = aud_sibuk(); if (b != sb) sb = b, segar = 2;
    if (b) { if (++anim % 6 == 0) segar = 1; }
    if (segar) { segar--; return 1; } return 0;
}

/* ================= layar ================= */
static void baris_kata(int x, int y, int w, int h, int pilihan, const char *k, const char *g, int qn) {
    if (pilihan) { kotak(x, y, w, h, 6, P(C_CARD2)); px_rect(x, y + 5, 3, h - 10, P(C_AC)); }
    int b = y + (h + 9) / 2, xx = x + 12; int n = 0; if (qn > 0 && (int)strlen(k) >= qn) n = qn;
    if (n) xx = teks(F_B13, xx, b, P(C_AC), k, n); xx = TS(F_B13, xx, b, P(C_TX), k + n) + 10; if (g && xx < x + w - 40) tekspot(F_R13, xx, b, P(C_MU), g, x + w - 8 - xx);
}
static void d_cari(void) {
    latar(); kotak(10, 8, 366, 26, 8, P(C_CARD)); ikon(IC_CARI, 18, 13, P(C_AC));
    int x = 42; if (nq) x = TS(F_B13, x, 26, P(C_TX), qry); else TS(F_R13, x + 5, 26, P(C_MU), idx ? "Ketik kata bahasa Indonesia" : "Ketik kata bahasa Inggris"); if (nq && qry[nq - 1] == ' ') x += 1;
    if (!fokus) px_rect(x + 1, 14, 2, 15, P(C_AC));
    if (nq) { char b[24]; int n = mode == 0 ? hhi - hlo : 0; if (n) { snprintf(b, 24, "%d kata", n); TS(F_R11, 368 - LB(F_R11, b), 25, P(C_MU), b); } }
    kotak(384, 8, 86, 26, 8, P(C_AF)); TS(F_B13, 394, 26, P(C_ON), idx ? "ID" : "EN"); ikon(IC_TUKAR, 419, 13, P(C_ON)); TS(F_B13, 443, 26, P(C_ON), idx ? "EN" : "ID");
    /* daftar */
    int n = nh(), y = 40, nb = 6;
    const char *hd = mode == 2 ? "TERAKHIR DIBUKA" : mode == 1 ? (n ? "TIDAK ADA YANG PERSIS. MUNGKIN MAKSUD ANDA:" : "TIDAK DITEMUKAN") : 0;
    if (!nq && idx == 0 && hari >= 0) {    /* kartu kata hari ini */
        kotak(10, y, 460, 34, 8, P(C_CARD)); TS(F_R11, 22, y + 13, P(C_AC), "KATA HARI INI"); int xx = TS(F_B13, 22, y + 28, P(C_TX), kata(hari)); tekspot(F_R13, xx + 10, y + 28, P(C_MU), hbr, 440 - xx); y += 39; nb = 4;
    }
    if (hd) { TS(F_R11, 22, y + 11, mode == 1 ? P(C_WR) : P(C_MU), hd); y += 16; nb = nb > 5 ? 5 : nb; }
    if (hsel < htop) htop = hsel; if (hsel >= htop + nb) htop = hsel - nb + 1;
    for (int k = 0; k < nb && htop + k < n; k++) { int i = hid(htop + k); ringkas(k, i); baris_kata(10, y + k * 23, 460, 22, htop + k == hsel, i >= 0 ? kata(i) : sv.his[htop + k], br[k], mode == 0 ? nq : 0); }
    if (n > nb) { int H = nb * 23 - 4, z = H * nb / n; if (z < 10) z = 10; px_rect(473, y + (H - z) * htop / (n - nb), 2, z, P(C_CARD2)); }
    /* papan tik */
    for (int r = 0; r < 3; r++) for (int c = 0; c < 10; c++) {
        int X = 10 + c * 46, Y = 182 + r * 23, k = huruf(r, c), s = !fokus && r == ky && c == kx, ok = boleh(k) && !(k == '<' && !nq);
        kotak(X, Y, 44, 21, 6, s ? P(C_AF) : ok ? P(C_CARD) : ALPHA(P(C_CARD), 110)); u32 cc = s ? P(C_ON) : ok ? P(C_TX) : ALPHA(P(C_MU), 110);
        if (k == '<') ikon(IC_HAPUS, X + 14, Y + 3, cc); else if (k == '_') ikon(IC_SPASI, X + 14, Y + 1, cc); else { char b[2] = {k, 0}; TS(F_B13, X + 22 - LB(F_B13, b) / 2, Y + 15, cc, b); }
    }
    if (fokus) HINT({IC_BX, "buka"}, {IC_BT, "papan tik"}, {-4, "tukar bahasa"}, {-3, "menu"});
    else HINT({IC_BX, "ketik"}, {IC_BS, "hapus"}, {-6, "pilih"}, {-2, "buka"}, {-4, "bahasa"}, {-3, "menu"});
}
static void gelombang(int x, int y, u32 c) { static const u8 A[4][3] = {{6, 12, 4}, {10, 6, 10}, {4, 10, 12}, {12, 4, 8}}; for (int i = 0; i < 3; i++) { int h = A[(anim / 6 + i) & 3][i]; px_rect(x + i * 4, y - h / 2, 2, h, c); } }
static void d_item(const It *t, int i, int oy) {
    int y = t->y + oy; u32 c = P(t->c);
    switch (t->k) {
    case I_TEKS: teks(t->f, t->x, y, c, t->s, t->n); break;
    case I_PIL: kotak(t->x, y, t->w, 15, 6, sv.tema == GELAP ? ALPHA(c, 38) : pastel(t->c)); teks(F_R11, t->x + 7, y + 11, c, t->s, t->n); break;
    case I_KARTU: kotak(t->x, y, t->w, t->h, 6, P(C_CARD2)); teks(F_R16, t->x + (t->w - lebar(F_R16, t->s, t->n)) / 2, y + 15, c, t->s, t->n); break;
    case I_CHIP: {
        int g = sv.tema == GELAP, on = i == sel; kotak(t->x, y, t->w, t->h, 6, on ? (g ? c : pastel(t->c)) : g ? P(C_CARD) : muda(pastel(t->c), 175));
        teks(t->f, t->x + 8, y + 14, on && g ? HEX(0x10151E) : P(C_TX), t->s, t->n); break; }
    case I_BARIS: { char w[KL], g[112]; FL(a, t->s, 0); FL(b, t->s, 2); snprintf(w, KL, "%.*s", an - 1, a + 1); snprintf(g, 112, "%.*s", bn, b); baris_kata(t->x, y, t->w, t->h, i == sel, w, g, 0); break; }
    case I_DENGAR: {
        const char *L = ln[t->n]; FL(jb, L, 0); FL(p, L, 1); FL(b, L, 2); kotak(t->x, y, t->w, t->h, 8, i == sel ? P(C_CARD2) : P(C_CARD)); if (i == sel) px_rect(t->x, y + 7, 3, t->h - 14, P(C_AC));
        ikon(IC_SUARA, t->x + 12, y + 7, c); int x = TS(F_B13, t->x + 34, y + 20, c, t->s); if (jbn > 1) x = teks(F_R11, x + 6, y + 19, P(C_MU), jb + 1, jbn - 1); x += 12; if (x < 92) x = 92;
        x = TS(F_R16, x, y + 20, P(C_MU), "/"); x = teks(F_R16, x, y + 20, P(C_TX), p, pn); x = TS(F_R16, x, y + 20, P(C_MU), "/"); if (x < 236) x = 236; teks(F_R16, x + 14, y + 20, c, b, bn); break; }
    }
}
static void d_kata(void) {
    latar(); int a = atasan(), v = 253 - a; px_clip(0, a, SW, v);
    int oy = a - 2 - gy; for (int i = 0; i < ni; i++) { int y = it[i].y + oy; if (y > 253 + 14 || y + it[i].h < a - 2) continue; d_item(&it[i], i, oy); }
    int m = maksg(); if (m) { int z = v * v / (v + m); if (z < 14) z = 14; px_rect(474, a + 2 + (v - 4 - z) * gy / m, 3, z, P(C_CARD2)); }
    px_clip(0, 0, 0, 0);
    int x = TS(LB(F_B24, judul) > 230 ? F_R16 : F_B24, 14, 30, P(C_TX), judul);
    if (rl) { TS(F_R11, x + 12, 29, P(C_MU), "Indonesia → Inggris"); px_rect(0, a - 1, SW, 1, P(C_LN)); HINT({IC_BX, "buka kata"}, {IC_BO, "kembali"}, {-3, "cari kata lain"}); return; }
    /* lafal utama */
    for (int i = 0; i < nln; i++) if (ln[i][0] == (sv.aksen ? 'M' : 'U')) {
        FL(p, ln[i], 1); FL(b, ln[i], 2); int pi = x + 16; if (pi + lebar(F_R16, p, pn) + lebar(F_R16, b, bn) + 40 > 412) { pi = x + 12; if (pi + lebar(F_R16, b, bn) < 412) teks(F_R16, pi, 29, P(C_AC), b, bn); break; }
        pi = TS(F_R16, pi, 29, P(C_MU), "/"); pi = teks(F_R16, pi, 29, P(C_MU), p, pn); pi = TS(F_R16, pi, 29, P(C_MU), "/"); teks(F_R16, pi + 12, 29, P(C_AC), b, bn); break;
    }
    kotak(416, 13, 26, 18, 6, P(C_CARD2)); TS(F_R11, 422, 26, P(C_AC), sv.aksen ? "US" : "UK");
    if (aud_sibuk()) gelombang(404 - 4, 22, P(C_AC));
    ikon(ada(sv.bm, sv.nbm, judul) >= 0 ? IC_TANDAF : IC_TANDA, 450, 14, P(C_A));
    /* tab */
    kotak(10, 46, 460, 28, 8, P(C_CARD)); for (int i = 0; i < 4; i++) { int X = 13 + i * 114; if (i == tab) kotak(X, 49, 112, 22, 6, P(C_AF)); TS(F_B13, X + 56 - LB(F_B13, TAB[i]) / 2, 64, i == tab ? P(C_ON) : P(C_MU), TAB[i]); }
    if ((tab == 1 || tab == 2) && sel >= 0 && intk[0]) {   /* arti kata yang disorot */
        px_rect(0, 253, SW, 19, P(C_CARD2)); int X = TS(F_B13, 14, 267, P(C_AC), intk); if (inti >= 0) { tekspot(F_R13, X + 10, 267, P(C_TX), int_, 380 - X); ikon(IC_BX, 412, 256, P(C_AC)); TS(F_R11, 430, 267, P(C_MU), "buka"); } else TS(F_R13, X + 10, 267, P(C_MU), "(belum ada di kamus)"); return;
    }
    if (tab == 3) HINT({IC_BX, "dengar"}, {-5, "tab"}, {-4, "UK / US"}, {IC_BO, "kembali"}, {-3, "cari"});
    else HINT({IC_BS, "dengar"}, {IC_BT, "simpan"}, {-5, "tab"}, {-4, "UK / US"}, {IC_BO, "kembali"}, {-3, "cari"});
}
static void kepala(const char *t, const char *s) { latar(); int x = TS(F_B24, 16, 31, P(C_TX), t); if (s) TS(F_R11, x + 12, 30, P(C_MU), s); px_rect(0, 43, SW, 1, P(C_LN)); }
static void d_menu(void) {
    kepala("Lema", "Kamus Inggris – Indonesia");
    for (int i = 0; i < 8; i++) {
        int y = 48 + i * 25; if (i == msel) { kotak(10, y, 460, 24, 6, P(C_CARD2)); px_rect(10, y + 5, 3, 14, P(C_AC)); } ikon(MI_[i], 24, y + 4, i == msel ? P(C_AC) : P(C_MU)); TS(F_B13, 50, y + 16, P(C_TX), MN[i]);
        char b[40] = ""; if (i == 0) snprintf(b, 40, "%d", sv.nbm); if (i == 1) snprintf(b, 40, "%d", sv.nhis); if (i == 4) strcpy(b, sv.aksen ? "US (Amerika)" : "UK (Inggris)"); if (i == 5) strcpy(b, sv.oto ? "Nyala" : "Mati"); if (i == 6) strcpy(b, NT[sv.tema]);
        TS(F_R13, 458 - LB(F_R13, b), y + 16, P(C_AC), b);
    }
    HINT({IC_BX, "pilih"}, {IC_BO, "kembali"});
}
static void d_daftar(void) {
    char b[32]; int n = ndaf(); snprintf(b, 32, "%d kata", n); kepala(dmode ? "Riwayat" : "Tersimpan", b);
    if (!n) TS(F_R13, 16, 70, P(C_MU), dmode ? "Belum ada kata yang dibuka." : "Belum ada. Tekan tombol segitiga di halaman kata untuk menyimpan.");
    for (int k = 0; k < 8 && dtop + k < n; k++) { int e = dtop + k; if (dbk[k] != e) { dbk[k] = e; int i = cari_tepat(dkata(e)); dbr[k][0] = 0; if (i >= 0) blob(0, 2, i, dbr[k], 112); } baris_kata(10, 48 + k * 25, 460, 24, e == dsel, dkata(e), dbr[k], 0); }
    HINT({IC_BX, "buka"}, {IC_BT, "hapus dari daftar"}, {-5, "halaman"}, {IC_BO, "kembali"});
}
static void d_panduan(void) {
    kepala("Panduan pelafalan", sv.aksen ? "contoh suara: US" : "contoh suara: UK");
    int p = psel / PBR * PBR; for (int k = 0; k < PBR && p + k < NBN + NBTIP; k++) {
        int i = p + k, y = 49 + k * 51; kotak(10, y, 460, 48, 8, i == psel ? P(C_CARD2) : P(C_CARD)); if (i == psel) px_rect(10, y + 12, 3, 24, P(C_AC));
        ni = 0;
        if (i < NBN) {
            const Bunyi *b = &BN[i]; kotak(22, y + 9, 46, 30, 8, sv.tema == GELAP ? ALPHA(P(b->g == 0 ? C_V : b->g == 1 ? C_N : C_A), 40) : pastel(b->g == 0 ? C_V : b->g == 1 ? C_N : C_A)); TS(F_R16, 45 - LB(F_R16, b->s) / 2, y + 30, P(b->g == 0 ? C_V : b->g == 1 ? C_N : C_A), b->s);
            int x = TS(F_B13, 80, y + 16, P(C_TX), b->c); x = TS(F_R13, x + 8, y + 16, P(C_AC), "dibaca"); TS(F_B13, x + 5, y + 16, P(C_AC), b->b); TS(F_R11, 458 - LB(F_R11, BG[b->g]), y + 15, P(C_MU), BG[b->g]);
            para(F_R11, C_MU, 80, y + 20, 380, 13, b->t, 999);
        } else { ikon(IC_INFO, 37, y + 16, P(C_AC)); para(F_R13, C_TX, 80, y + 7, 380, 16, BTIP[i - NBN], 999); }
        for (int j = 0; j < ni; j++) teks(it[j].f, it[j].x, it[j].y, P(it[j].c), it[j].s, it[j].n);
    }
    HINT({IC_BX, "dengar contoh"}, {-5, "halaman"}, {-4, "UK / US"}, {IC_BO, "kembali"});
}
static void d_tentang(void) {
    kepala("Tentang", "Lema 1.0"); ni = 0;
    kotak(10, 50, 460, 42, 8, P(C_CARD)); TS(F_R11, 22, 66, P(C_MU), "Dibuat oleh"); TS(F_B13, 22, 83, P(C_TX), "Dea Avega Editya"); TS(F_R11, 250, 66, P(C_MU), "Dikembangkan dengan model"); TS(F_B13, 250, 83, P(C_AC), "Claude Opus 5.6");
    char b[128]; snprintf(b, 128, "%u lema Inggris, %u kata Indonesia, tanpa internet.", (unsigned)NW[0], (unsigned)NW[1]);
    static const char *const T[] = {"Arti: kosakata inti ditulis untuk aplikasi ini; sisanya (tanda ≈) dari Wordnet Bahasa (MIT) dan FreeDict/WikDict (CC BY-SA).", "Definisi dan tesaurus: WordNet 3.0, Princeton University.", "Kolokasi: dihitung dari Google Books Ngram (CC BY).", "Pelafalan: CMUdict, ipa-dict, eSpeak NG. Suara dibuat komputer dengan Piper, dari rekaman LibriTTS-R (CC BY) dan LibriVox (domain publik).", "Huruf: Inter (OFL) dan DejaVu Sans."};
    int y = para(F_R13, C_TX, 16, 97, 448, 18, b, 999) + 2; for (int i = 0; i < 5; i++) y = para(F_R11, C_MU, 16, y, 448, 14, T[i], 999) + 4;
    for (int j = 0; j < ni; j++) teks(it[j].f, it[j].x, it[j].y, P(it[j].c), it[j].s, it[j].n);
    HINT({IC_BO, "kembali"});
}
void app_draw(void) {
    if (layar == L_CARI) d_cari(); else if (layar == L_KATA) d_kata(); else if (layar == L_MENU) d_menu(); else if (layar == L_DAFTAR) d_daftar(); else if (layar == L_PANDUAN) d_panduan(); else d_tentang();
    if (tpesan) { int w = LB(F_B13, pesan) + 28; kotak(240 - w / 2, 222, w, 26, 11, P(C_TX)); TS(F_B13, 254 - w / 2, 239, P(C_BG), pesan); }
}
int app_init(void) {
    u32 h[4]; if (!dat_read(0, h, 16) || memcmp(h, "LEMA", 4) || h[1] > 40) return 0;
    NW[0] = h[2]; NW[1] = h[3]; static struct { char t[8]; u32 o, n; } S[40]; if (!dat_read(16, S, h[1] * 16)) return 0;
    static const char *const T[6] = {"SOF", "STR", "BOF", "BRF", "ROF", "REC"};
    for (u32 i = 0; i < h[1]; i++) {
        Sec c = {S[i].o, S[i].n}; const char *t = S[i].t;
        if (!strcmp(t, "GLYF")) sGl = c; else if (!strcmp(t, "FONT")) sFo = c; else if (!strcmp(t, "IKON")) sIkon = c; else if (!strncmp(t, "TEX", 3)) { int k = t[3] - '0'; if (k < TEX_N) sTex[k] = c; }
        else for (int k = 0; k < 6; k++) if (!strcmp(t + 1, T[k])) SX[t[0] == 'I'][k] = c;
    }
    GL = mem_alloc(sGl.len); if (!GL || !dat_read(sGl.off, GL, sGl.len) || !dat_read(sFo.off, FO, sizeof FO)) return 0;
    for (int f = 0; f < F_N; f++) for (int c = 0; c < 95; c++) { AS[f][c] = 0xffff; for (int i = FO[f].g0; i < FO[f].g0 + FO[f].n; i++) if (GL[i].cp == c + 32) { AS[f][c] = i; break; } }
    for (int i = 0; i < TEX_N; i++) { u8 *p = mem_alloc(sTex[i].len); if (!p || !dat_read(sTex[i].off, p, sTex[i].len)) return 0; TX[i] = (Tex){p, 512, sTex[i].len / 256}; }
    { u8 *p = mem_alloc(sIkon.len); if (!p || !dat_read(sIkon.off, p, sIkon.len)) return 0; TI = (Tex){p, 128, 64}; }
    sofcap = SX[0][0].len > SX[1][0].len ? SX[0][0].len : SX[1][0].len; strcap = SX[0][1].len > SX[1][1].len ? SX[0][1].len : SX[1][1].len;
    sof = mem_alloc(sofcap); str = mem_alloc(strcap); if (!sof || !str) return 0;
    if (!plat_load(&sv, sizeof sv) || sv.magic != 0x324D454C || sv.tema >= NTEMA || sv.sum != sumsv()) { memset(&sv, 0, sizeof sv); sv.magic = 0x324D454C; sv.oto = 1; }
    if (!muat(0)) return 0;
    kata_hari(); if (sv.bhs && !muat(1)) return 0;
    cari(); return 1;
}
