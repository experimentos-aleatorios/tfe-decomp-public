/*
 * probes/r_4294e0/READABLE.c -- Clean C reconstruction of 0x004294e0 (116 B + 12 B align = 128 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004294e0..0x00429560 (TU 13, GAME).
 * - Semantics: Updates a sprite/quad state struct: clears on state 0x10; otherwise
 *   clamps f44, shrinks f2c/f2e/f30 by 8 if oversized, advances f38 by 2, sets
 *   f1c/f1e/f20, and dispatches fn_425720 (0x00425720).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct S {
    short f0;
    unsigned char pad2[0x1c - 2];
    short f1c;
    short f1e;
    short f20;
    unsigned char pad22[0x2c - 0x22];
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[0x36 - 0x32];
    short f36;
    short f38;
    unsigned char pad3a[0x44 - 0x3a];
    int f44;
} S;

extern short g_00a5c66a;
extern int g_00a2d7ec;
extern void __fastcall fn_425720(S *p, int x, int y, int z);

void __fastcall t_4294e0(S *p)
{
    short v = p->f38;
    if (v == 0x10) {
        p->f0 = 0;
        return;
    }
    if (p->f44 > 0x10101) {
        p->f44 += 0xfffefeff;
    }
    if (p->f2c > 0x20) {
        p->f2c -= 8;
        p->f2e -= 8;
        p->f30 -= 8;
    }
    p->f38 = v + 2;
    p->f1c = 0;
    p->f1e = 0x400 - g_00a5c66a;
    p->f20 = 0xc00;
    fn_425720(p, g_00a2d7ec, p->f44, 0);
}
