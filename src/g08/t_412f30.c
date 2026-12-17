/*
 * probes/r_413000/READABLE.c -- Clean C reconstruction of 0x00412f30..0x004130d0 (407 B code / 416 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00412f30..0x004130d0 (407 B code / 416 B span, merged census rows
 *   0x00412f30 [208 B, g08] + 0x00413000 [112 B, g09] + 0x00413070 [96 B, g10], GAME).
 *   Note: Census falsely split twice mid-instruction on 0xCC bytes inside
 *   `mov esi, ds:0x00a2d7cc` (0x00412ffd) and `mov edx, ds:0x00a2d7cc` (0x0041306d).
 * - Semantics: Draws a rotated 32x32 HUD/compass textured quad (POLY_FT4) centered at
 *   (160, 210) using rsin(-angle) / rcos(-angle) (fn_40cff0 / fn_40d010), submits it to
 *   g_00a2d7d4 via fn_454d20 (AddPrim), and advances g_00a2d7cc (+0x28) and g_00a2d7e4 (+1)
 *   when g_00a2d7e4 != 0x310.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 416/416 B merged span (407 B code, 9 B 0x90 pad), 0 differing bytes,
 *   34/34 DIR32/REL32 relocations exact against PC.EXE, zero .data/.rdata/.bss sections,
 *   lawcheck --strict-code CLEAN.
 */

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
extern int g_00a365e0;
extern unsigned short g_00a3660a;

extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);
extern void __fastcall fn_454d20(void *ot, POLY_FT4 *prim);

void __fastcall t_412f30(int angle)
{
    int s, c, dx, dy;

    s = fn_40cff0(-angle);
    c = fn_40d010(-angle);
    dx = ((s - c) * 16) >> 14;
    dy = ((c + s) * 16) >> 14;

    if (g_00a2d7e4 != 0x310) {
        g_00a2d7cc->code = 0x2c;
        g_00a2d7cc->code &= 0xfe;
        g_00a2d7cc->code &= 0xfd;
        *(unsigned int *)&g_00a2d7cc->r0 = 0x2c808080;

        g_00a2d7cc->x0 = (short)(0xa0 - dx);
        g_00a2d7cc->x1 = (short)(dy + 0xa0);
        g_00a2d7cc->x2 = (short)(0xa0 - dy);
        g_00a2d7cc->x3 = (short)(dx + 0xa0);

        g_00a2d7cc->y0 = (short)(0xd2 - dy);
        g_00a2d7cc->y1 = (short)(0xd2 - dx);
        g_00a2d7cc->y2 = (short)(dx + 0xd2);
        g_00a2d7cc->y3 = (short)(dy + 0xd2);

        g_00a2d7cc->u0 = 0x20;
        g_00a2d7cc->u2 = 0x20;
        g_00a2d7cc->u3 = 0x3f;
        g_00a2d7cc->u1 = 0x3f;

        g_00a2d7cc->v1 = 0xe0;
        g_00a2d7cc->v0 = 0xe0;
        g_00a2d7cc->v3 = 0xff;
        g_00a2d7cc->v2 = 0xff;

        g_00a2d7cc->tpage = (unsigned short)(g_00a365e0 + 0x5f);
        g_00a2d7cc->clut = g_00a3660a;

        fn_454d20(g_00a2d7d4, g_00a2d7cc);
        g_00a2d7cc++;
        g_00a2d7e4++;
    }
}
