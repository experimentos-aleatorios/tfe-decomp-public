/*
 * probes/r_4305e0/READABLE.c
 *
 * MATCHED: 0x004305e0..0x00430630 (67 B code / 80 B span, TU g15)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 4/4 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Semantics: Decrements `p->f2c2` by `d`; if `d > 0`, `p->flags & 1`, and HUD flag bit
 *   `0x200` is clear, clears bits `0x0c00`, sets bit `0x0200`, sets `g_00a68fe6 = 0x7a` and
 *   `g_00a68fe4 = 0`.
 * - Breakthrough: Declaring `g_00a68fc4` as a 4-byte `struct { short flags; short pad_02; }`
 *   causes MSVC 5.0 to emit 5-byte 32-bit load (`mov eax, ds:0xa68fc4`) + 8-bit `and/or ah` +
 *   6-byte 16-bit store (`mov ds:0xa68fc4, ax`) cleanly without manual bit-twiddling (`d=6 -> 0`).
 */

typedef struct HudFlags {
    short flags;
    short pad_02;
} HudFlags;

extern HudFlags g_00a68fc4;
extern short g_00a68fe4;
extern short g_00a68fe6;

typedef struct Obj {
    unsigned char pad0[0x248];
    unsigned char flags;
    unsigned char pad1[0x2c2 - 0x249];
    short f2c2;
} Obj;

void __fastcall t_4305e0(Obj *p, int d)
{
    p->f2c2 -= (short)d;
    if (d <= 0) return;
    if (!(p->flags & 1)) return;
    if (g_00a68fc4.flags & 0x200) return;

    g_00a68fe6 = 0x7a;
    g_00a68fe4 = 0;
    g_00a68fc4.flags &= ~0x0c00;
    g_00a68fc4.flags |= 0x0200;
}
