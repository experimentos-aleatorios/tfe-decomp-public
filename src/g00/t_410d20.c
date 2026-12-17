/*
 * src/g00/t_410d20.c -- Clean C reconstruction of 0x00410d20 (43 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410d20..0x00410d50 (TU 0, GAME).
 * - Semantics: If bit 3 (0x8) of p->flags (+0x248) is clear, stamps g_004c6538 into
 *   p->f288 and p->f278 and sets bit 3.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity_410d20 {
    unsigned char pad0[0x248];
    unsigned int flags;
    unsigned char pad24c[0x2c];
    int f278;
    unsigned char pad27c[0xc];
    int f288;
} Entity_410d20;

extern int g_004c6538;

void __fastcall t_410d20(Entity_410d20 *p)
{
    if (!(p->flags & 0x8)) {
        p->f288 = g_004c6538;
        p->f278 = g_004c6538;
        p->flags |= 0x8;
    }
}
