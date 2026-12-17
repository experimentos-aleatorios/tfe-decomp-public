/*
 * src/g00/t_422bb0.c -- Clean C reconstruction of 0x00422bb0 (76 B + 4 B align = 80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422bb0..0x00422bff (TU 12, region GAME).
 * - Semantics: Reads two signed bytes at offsets +4/+5 of the global struct pointed to
 *   by g_004b5c58, sign-extends each to a short, and stores them to two pairs of
 *   globals (0xa38124/0xa4a0bc and 0xa38126/0xa4a0be). Then clears two byte flags
 *   (0xa4a06f, 0xa380d7) and sets four byte flags (0xa4a070, 0xa380d8, 0xa4a06e,
 *   0xa380d6) to 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 76/76 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct S_4b5c58 {
    unsigned char pad0[4];
    signed char f4;
    signed char f5;
} S_4b5c58;

extern S_4b5c58 *g_004b5c58;
extern short g_00a38124;
extern short g_00a4a0bc;
extern short g_00a38126;
extern short g_00a4a0be;
extern unsigned char g_00a4a06f;
extern unsigned char g_00a380d7;
extern unsigned char g_00a4a070;
extern unsigned char g_00a380d8;
extern unsigned char g_00a4a06e;
extern unsigned char g_00a380d6;

void __fastcall t_422bb0(void)
{
    S_4b5c58 *p = g_004b5c58;
    short v = p->f4;
    g_00a38124 = v;
    g_00a4a0bc = v;
    v = p->f5;
    g_00a38126 = v;
    g_00a4a0be = v;
    g_00a4a06f = 0;
    g_00a380d7 = 0;
    g_00a4a070 = 1;
    g_00a380d8 = 1;
    g_00a4a06e = 1;
    g_00a380d6 = 1;
}
