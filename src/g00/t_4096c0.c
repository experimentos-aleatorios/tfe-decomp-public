/*
 * probes/r_4096c0/READABLE.c -- Clean C reconstruction of 0x004096c0 (117 B + 11 B align = 128 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004096c0..0x00409f3f (TU 0, GAME region); 5 direct callers.
 * - Semantics: Given a player/object state with a "flags" bit at +0x248, when bit 0 is
 *   clear the draw width at +0x2de is zeroed and the function returns. Otherwise a
 *   width is selected from f9 (+0x309), f5 (+0x305), a signed short threshold at
 *   +0x2c0 (> 50), and an unsigned byte at +0x2f2; the width is 0x1400, 0xdc0, or
 *   0xc80. Then a global shadow word at 0x004c6540 is copied to +0x268, a flag byte
 *   at 0x004c63c4 is cleared, and the linked inner structure at +0x20 has its short
 *   at +0x42 set to 0x4000.
 * - Globals: g_004c6540 (int, copied into object field +0x268),
 *   g_004c63c4 (byte flag cleared to 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B built, 0 differing bytes vs 117 B target code,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Inner {
    unsigned char _pad[0x42];
    unsigned short field_42;
} Inner;

typedef struct Obj {
    unsigned char _p0[0x20];
    Inner *inner;
    unsigned char _p1[0x248 - 0x24];
    unsigned char flag;
    unsigned char _p2[0x268 - 0x249];
    int val;
    unsigned char _p3[0x2c0 - 0x26c];
    short cmpval;
    unsigned char _p4[0x2de - 0x2c2];
    unsigned short de;
    unsigned char _p5[0x2f2 - 0x2e0];
    unsigned char f2;
    unsigned char _p6[0x305 - 0x2f3];
    unsigned char f5;
    unsigned char _p7[0x309 - 0x306];
    unsigned char f9;
} Obj;

extern int g_004c6540;
extern unsigned char g_004c63c4;

void __fastcall t_4096c0(Obj *p)
{
    if (p->flag & 1) {
        if (p->f9 != 0 || (p->f5 != 0 && p->cmpval > 0x32)) {
            p->de = 0x1400;
        } else if (p->f2 < 2) {
            p->de = 0xc80;
        } else {
            p->de = 0xdc0;
        }
        {
            Inner *q;
            g_004c63c4 = 0;
            p->val = g_004c6540;
            q = p->inner;
            q->field_42 = 0x4000;
        }
    } else {
        p->de = 0;
    }
}
