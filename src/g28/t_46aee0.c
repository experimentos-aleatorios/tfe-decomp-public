/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046aee0..0x0046af70 (TU 28, 133 B code / 144 B span).
 * - Semantics: Translates a 2D quad primitive by screen origin (g_00534a70, g_00534a74),
 *   builds its 4 corner vertices, and submits via fn_469af0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef struct Prim {
    unsigned char pad0[4];
    unsigned char c4;
    unsigned char c5;
    unsigned char c6;
    unsigned char pad7;
    short x;
    short y;
} Prim;

typedef struct QuadVert {
    short x;
    short y;
} QuadVert;

typedef struct QuadBuf {
    unsigned char pad0[4];
    unsigned char c4;
    unsigned char c5;
    unsigned char c6;
    unsigned char pad7;
    QuadVert v[4];
} QuadBuf;

extern int g_00534a70;
extern int g_00534a74;
extern void __fastcall fn_469af0(QuadBuf *buf, int count, void *arg);

void __fastcall t_46aee0(Prim *p, void *arg2, int w, int h)
{
    QuadBuf buf;
    int gx;
    int gy;
    short x;
    short y;

    --w;
    --h;
    buf.c4 = p->c4;
    buf.c5 = p->c5;
    buf.c6 = p->c6;
    gx = g_00534a70;
    p->x = (short)(p->x - gx);
    x = p->x;
    gy = g_00534a74;
    p->y = (short)(p->y - gy);
    y = p->y;

    buf.v[0].x = x;
    buf.v[0].y = y;
    buf.v[1].x = (short)(x + w);
    buf.v[1].y = y;
    buf.v[2].x = x;
    buf.v[2].y = (short)(p->y + h);
    buf.v[3].x = (short)(x + w);
    buf.v[3].y = (short)(p->y + h);

    fn_469af0(&buf, 4, arg2);
}
