/*
 * Probe r_435110 - PC.EXE VA 0x00435110
 *
 * PORT NOTES:
 * - Target: 243 B code / 256 B span (TU 18, GAME).
 * - __fastcall: ecx = out (short*), returns the selected 16-bit id.
 * - Iteration limit lives in bp; bx walks down from limit-1 with wrap to 19.
 */

#include <stddef.h>

typedef struct Buf {
    int a;
    int b;
    short w;
    short h;
    int pad;
} Buf;

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

extern int g_00a36630;
extern short g_00a36634[20];
extern short g_00a3665c[20];
extern AnimInfo *g_00a2fa00;
extern void *g_00a2fac0;

extern void __fastcall fn_43b0f0(short id, Buf *out);
extern int __fastcall fn_445950(short id);
extern int __fastcall fn_41f100(void *ctx, int a, int b, int c);

short __fastcall t_435110(short *out)
{
    Buf buf;
    short n = (short)g_00a36630;
    short bx;

    bx = n ? (short)(n - 1) : 19;

    for (; bx != n; bx = bx ? (short)(bx - 1) : 19) {
        short id = g_00a36634[(short)bx];
        int val;

        fn_43b0f0(id, &buf);
        if (g_00a3665c[(short)bx] != 0)
            val = *(int *)&buf.h;
        else
            val = *(int *)&buf.w;

        if (fn_445950(id) == 0) {
            AnimInfo *ai = &g_00a2fa00[(short)id];
            if (fn_41f100(g_00a2fac0, -(int)ai->fieldA,
                          (int)ai->fieldC, val) == 0) {
                *out = g_00a3665c[(short)bx];
                return g_00a36634[(short)bx];
            }
        }
    }

    {
        short ti = n ? (short)(n - 1) : 19;
        short id = g_00a36634[(short)ti];
        fn_43b0f0(id, &buf);
        *out = g_00a3665c[(short)ti];
        return id;
    }
}
