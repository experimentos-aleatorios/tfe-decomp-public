#include <stdio.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004194c0..0x00419d50 (GAME / TU 11), 2177 B code / 2192 B span.
 * - Semantics: recursive terrain-quad subdivision. __fastcall arg (ECX) points at a
 *   6-dword descriptor {f0,f4,f8,fc,f10,f14}; fc selects the sub-division branch.
 *   Interpolation weights come from fn_418d80() and a per-quad byte table; the
 *   results feed fn_419150 (geometry emitter) and the two children recurse.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <windows.h>

typedef struct Vec3s {
    short x, y, z, w;
} Vec3s;

/* 0x14-byte quad record; short array at +8, int at +0x10. */
typedef struct Rec4194C0 {
    unsigned char pad08[8];
    unsigned short w[4];
    int f10;
} Rec4194C0;

/* 0x30-byte vertex record (12 ints). */
typedef struct Vert4194C0 {
    int v[12];
} Vert4194C0;

typedef struct Arg4194C0 {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    Vec3s *f14;
} Arg4194C0;

extern int __fastcall fn_418d80(void);
extern int __fastcall fn_419150(int a, int b, int c, int d,
                                Vec3s *p1, Vec3s *p2, Vec3s *p3);

extern int g_004b2ae8[];
extern int g_00a5c814, g_00a5c818, g_00a5c81c, g_00a5c820, g_00a5c824;
extern int g_00a5c828, g_00a5c82c;
extern Vec3s g_00a5c830;
extern Rec4194C0 *g_00a5c838;
extern Vec3s g_00a5f660[];
extern Vert4194C0 *g_00a5f864;
extern unsigned char *g_00a5f868;
extern int g_00a5f86c, g_00a5f874;
extern Vec3s g_00a5f878;
extern Vert4194C0 g_00a5f880[];
extern int g_00a5f890[];
extern Rec4194C0 g_00a5fe80[];
extern int g_00a60100, g_00a60104, g_00a60108, g_00a6010c;

void __fastcall t_4194c0(Arg4194C0 *a)
{
    Arg4194C0 child;
    int w, fac0, fac1;
    unsigned char *tp;
    unsigned int n;

    fac0 = fn_418d80() & 0x3f;
    n = g_00a5c81c = a->f8;
    g_00a5c838 = &g_00a5fe80[a->f0 + a->f4];
    g_00a5f868 = (unsigned char *)g_00a5c838->w;
    g_00a5f864 = &g_00a5f880[a->f0];
    g_00a5c828 = g_004b2ae8[n];
    g_00a5c820 = g_004b2ae8[(n + 1) & 3];
    g_00a5c824 = g_004b2ae8[(n - 2) & 3];
    g_00a5c82c = g_004b2ae8[(n - 1) & 3];
    g_00a60100 = g_00a5f864->v[n];
    g_00a6010c = g_00a5f864->v[(n + 1) & 3];
    g_00a60108 = g_00a5f864->v[(n - 2) & 3];
    g_00a60104 = g_00a5f864->v[(n - 1) & 3];

    if (a->fc == 0) {
        w = a->f10;
        g_00a5c814 = (g_00a5f868[g_00a5c828 * 2] * w +
                      g_00a5f868[g_00a5c820 * 2] * (0x40 - w)) >> 6;
        g_00a5c818 = (g_00a5f868[g_00a5c828 * 2 + 1] * w +
                      g_00a5f868[g_00a5c820 * 2 + 1] * (0x40 - w)) >> 6;
        if (fn_419150(g_00a5c838->w[g_00a5c828], (g_00a5c818 << 8) + g_00a5c814,
                      g_00a5c838->w[g_00a5c82c], g_00a5c838->f10,
                      &g_00a5f660[g_00a60100], a->f14,
                      &g_00a5f660[g_00a60104]))
            return;
        if (fn_419150((g_00a5c818 << 8) + g_00a5c814, g_00a5c838->w[g_00a5c820],
                      g_00a5c838->w[g_00a5c824], g_00a5c838->f10,
                      a->f14, &g_00a5f660[g_00a6010c],
                      &g_00a5f660[g_00a60108]))
            return;
        g_00a5f86c = (g_00a5f868[g_00a5c824 * 2] * fac0 +
                      g_00a5f868[g_00a5c82c * 2] * (0x40 - fac0)) >> 6;
        g_00a5f874 = (g_00a5f868[g_00a5c824 * 2 + 1] * fac0 +
                      g_00a5f868[g_00a5c82c * 2 + 1] * (0x40 - fac0)) >> 6;
        g_00a5c830.x = (g_00a5f660[g_00a60108].x * fac0 +
                        g_00a5f660[g_00a60104].x * (0x40 - fac0)) >> 6;
        g_00a5c830.y = (g_00a5f660[g_00a60108].y * fac0 +
                        g_00a5f660[g_00a60104].y * (0x40 - fac0)) >> 6;
        g_00a5c830.z = (g_00a5f660[g_00a60108].z * fac0 +
                        g_00a5f660[g_00a60104].z * (0x40 - fac0)) >> 6;
        g_00a5c830.w = (g_00a5f660[g_00a60104].w +
                        g_00a5f660[g_00a60108].w) >> 1;
        if (fn_419150((g_00a5c818 << 8) + g_00a5c814,
                      (g_00a5f874 << 8) + g_00a5f86c,
                      g_00a5c838->w[g_00a5c82c], g_00a5c838->f10,
                      a->f14, &g_00a5c830, &g_00a5f660[g_00a60104]))
            return;
        if (fn_419150((g_00a5c818 << 8) + g_00a5c814, g_00a5c838->w[g_00a5c824],
                      (g_00a5f874 << 8) + g_00a5f86c, g_00a5c838->f10,
                      a->f14, &g_00a5f660[g_00a60108], &g_00a5c830))
            return;

        if (g_00a5f864->v[((g_00a5c81c - 2) & 3) + 8]) {
            child.f0 = g_00a5f890[((g_00a5c81c - 2) & 3) + a->f0 * 12];
            child.f4 = a->f4;
            child.f8 = g_00a5c81c;
            child.fc = 0;
            child.f10 = 0x40 - fac0;
            child.f14 = &g_00a5c830;
            t_4194c0(&child);
        }
        if (g_00a5f864->v[((g_00a5c81c - 1) & 3) + 8]) {
            child.f0 = g_00a5f890[((g_00a5c81c - 1) & 3) + a->f0 * 12];
            child.f4 = a->f4;
            child.f8 = (g_00a5c81c + 1) & 3;
            child.fc = 1;
            t_4194c0(&child);
        }
        return;
    }

    fac1 = fn_418d80();
    tp = g_00a5f868;
    g_00a5c814 = (tp[g_00a5c820 * 2] * fac0 +
                  tp[g_00a5c824 * 2] * (0x40 - fac0)) >> 6;
    g_00a5c818 = (tp[g_00a5c820 * 2 + 1] * fac0 +
                  tp[g_00a5c824 * 2 + 1] * (0x40 - fac0)) >> 6;
    fac1 &= 0x3f;
    g_00a5f86c = (tp[g_00a5c824 * 2] * fac1 +
                  tp[g_00a5c82c * 2] * (0x40 - fac1)) >> 6;
    g_00a5f874 = (tp[g_00a5c824 * 2 + 1] * fac1 +
                  tp[g_00a5c82c * 2 + 1] * (0x40 - fac1)) >> 6;

    g_00a5c830.x = (g_00a5f660[g_00a6010c].x * fac0 +
                    g_00a5f660[g_00a60108].x * (0x40 - fac0)) >> 6;
    g_00a5c830.y = (g_00a5f660[g_00a6010c].y * fac0 +
                    g_00a5f660[g_00a60108].y * (0x40 - fac0)) >> 6;
    g_00a5c830.z = (g_00a5f660[g_00a6010c].z * fac0 +
                    g_00a5f660[g_00a60108].z * (0x40 - fac0)) >> 6;
    g_00a5f878.x = (g_00a5f660[g_00a60104].x * (0x40 - fac1) +
                    g_00a5f660[g_00a60108].x * fac1) >> 6;
    g_00a5f878.y = (g_00a5f660[g_00a60104].y * (0x40 - fac1) +
                    g_00a5f660[g_00a60108].y * fac1) >> 6;
    g_00a5f878.z = (g_00a5f660[g_00a60104].z * (0x40 - fac1) +
                    g_00a5f660[g_00a60108].z * fac1) >> 6;
    g_00a5c830.w = (g_00a5f660[g_00a60104].w +
                    g_00a5f660[g_00a60108].w) >> 1;

    if (fn_419150(g_00a5c838->w[g_00a5c828], g_00a5c838->w[g_00a5c820],
                  (g_00a5c818 << 8) + g_00a5c814, g_00a5c838->f10,
                  &g_00a5f660[g_00a60100], &g_00a5f660[g_00a6010c],
                  &g_00a5c830))
        return;
    if (fn_419150(g_00a5c838->w[g_00a5c828], (g_00a5c818 << 8) + g_00a5c814,
                  g_00a5c838->w[g_00a5c824], g_00a5c838->f10,
                  &g_00a5f660[g_00a60100], &g_00a5c830,
                  &g_00a5f660[g_00a60108]))
        return;
    if (fn_419150(g_00a5c838->w[g_00a5c828], g_00a5c838->w[g_00a5c824],
                  (g_00a5f874 << 8) + g_00a5f86c, g_00a5c838->f10,
                  &g_00a5f660[g_00a60100], &g_00a5f660[g_00a60108],
                  &g_00a5f878))
        return;
    if (fn_419150(g_00a5c838->w[g_00a5c828], (g_00a5f874 << 8) + g_00a5f86c,
                  g_00a5c838->w[g_00a5c82c], g_00a5c838->f10,
                  &g_00a5f660[g_00a60100], &g_00a5f878,
                  &g_00a5f660[g_00a60104]))
        return;

    if (g_00a5f864->v[((g_00a5c81c + 1) & 3) + 8]) {
        child.f0 = g_00a5f890[((g_00a5c81c + 1) & 3) + a->f0 * 12];
        child.f4 = a->f4;
        child.f8 = g_00a5c81c;
        child.fc = 1;
        t_4194c0(&child);
    }
    if (g_00a5f864->v[((g_00a5c81c - 2) & 3) + 8]) {
        child.f0 = g_00a5f890[((g_00a5c81c - 2) & 3) + a->f0 * 12];
        child.f4 = a->f4;
        child.f8 = g_00a5c81c;
        child.fc = 1;
        t_4194c0(&child);
    }
}
