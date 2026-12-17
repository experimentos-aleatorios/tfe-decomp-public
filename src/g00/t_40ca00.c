/*
 * src/g00/t_40ca00.c -- Clean C reconstruction of 0x0040ca00 (30 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040ca00..0x0040ca20 (TU 0, GAME, leaf).
 * - Semantics: Reads flags at p+0x248; if bit 0x4000 is set and bit 0x02000000 is clear,
 *   returns unchanged; otherwise sets bit 0x00400000 in p->flags.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity_40ca00 {
    unsigned char pad[0x248];
    unsigned int flags;
} Entity_40ca00;

void __fastcall t_40ca00(Entity_40ca00 *p)
{
    unsigned int x = p->flags;
    if (x & 0x4000) {
        if (!(x & 0x2000000))
            return;
    }
    p->flags = x | 0x400000;
}
