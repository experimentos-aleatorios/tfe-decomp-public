/*
 * probes/r_412ca0/READABLE.c -- Clean C reconstruction of 0x00412c30..0x00412e00 (456 B code / 464 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00412c30..0x00412e00 (456 B code / 464 B span, merged census rows
 *   0x00412c30 [112 B, g04] + 0x00412ca0 [64 B, g05] + 0x00412ce0 [128 B, g06] +
 *   0x00412d60 [80 B, g07] + 0x00412db0 [80 B, g08], GAME).
 *   Note: Census falsely split 4x mid-instruction on 0xCC bytes inside
 *   `ds:0x00a2d7cc` loads (at 0x412c9e, 0x412cdd, 0x412d5d, 0x412dae).
 * - Semantics: Draws a horizontal HUD bar segment (POLY_FT4) using idx/x/y/step/abr/clut
 *   (offsetting y by -step/16 when idx == 1, U=[0x41,0x73], V=[0x80,0x89] flipped by idx==0),
 *   submits it to g_00a2d7d4 via fn_454d20 (AddPrim), and advances g_00a2d7cc (+0x28)
 *   and g_00a2d7e4 (+1) when g_00a2d7e4 != 0x310.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 464/464 B merged span (456 B code, 8 B 0x90 pad), 0 differing bytes,
 *   33/33 DIR32/REL32 relocations exact against PC.EXE, zero .data/.rdata/.bss sections,
 *   lawcheck --strict-code CLEAN.
 */

#include <windows.h>

typedef struct POLY_FT4 {
    unsigned int tag;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad1;
    short x3, y3;
    unsigned char u3, v3;
    unsigned short pad2;
} POLY_FT4;

extern POLY_FT4 *g_00a2d7cc;
extern void *g_00a2d7d4;
extern int g_00a2d7e4;
extern int g_00a365dc;

extern void __fastcall fn_454d20(void *ot, POLY_FT4 *prim);

void __fastcall t_412c30(int idx, int x, int y, int step, int abr, unsigned short clut)
{
    int oct, yy;

    if (idx == 1) {
        yy = y - step / 16;
    } else {
        yy = y;
    }
    oct = step / 8;

    if (g_00a2d7e4 != 0x310) {
        g_00a2d7cc->code = 0x2c;
        *(unsigned int *)&g_00a2d7cc->r0 = 0x2c808080;
        g_00a2d7cc->code &= 0xfe;
        if (abr == 1) {
            g_00a2d7cc->code &= 0xfd;
        } else {
            g_00a2d7cc->code |= 2;
        }

        g_00a2d7cc->x2 = (short)(x + oct);
        g_00a2d7cc->x0 = g_00a2d7cc->x2;
        g_00a2d7cc->x3 = (short)(x + step - oct + step / 4);
        g_00a2d7cc->x1 = g_00a2d7cc->x3;

        g_00a2d7cc->y1 = (short)(yy + step * idx);
        g_00a2d7cc->y0 = g_00a2d7cc->y1;
        g_00a2d7cc->y2 = (short)(yy + step * idx + step / 4);
        g_00a2d7cc->y3 = g_00a2d7cc->y2;

        g_00a2d7cc->u0 = 0x41;
        g_00a2d7cc->u2 = 0x41;
        g_00a2d7cc->u3 = 0x73;
        g_00a2d7cc->u1 = 0x73;

        if (idx == 0) {
            g_00a2d7cc->v1 = 0x80;
            g_00a2d7cc->v0 = 0x80;
            g_00a2d7cc->v3 = 0x89;
            g_00a2d7cc->v2 = 0x89;
        } else {
            g_00a2d7cc->v1 = 0x89;
            g_00a2d7cc->v0 = 0x89;
            g_00a2d7cc->v3 = 0x80;
            g_00a2d7cc->v2 = 0x80;
        }

        g_00a2d7cc->tpage = (unsigned short)((abr << 5) + g_00a365dc - 1);
        g_00a2d7cc->clut = clut;

        fn_454d20(g_00a2d7d4, g_00a2d7cc);
        g_00a2d7cc++;
        g_00a2d7e4++;
    }
}
