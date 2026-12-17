/*
 * src/g00/t_40c9e0.c -- Clean C reconstruction of 0x0040c9e0 (30 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040c9e0..0x0040ca00 (TU 0, GAME, leaf).
 * - Semantics: If obj->flags (+0x248) does not have bit 0x4000 set OR has bit 0x02000000 set,
 *   sets bit 0x00200000 in obj->flags.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity_40c9e0 {
    unsigned char pad[0x248];
    unsigned int flags;
} Entity_40c9e0;

void __fastcall t_40c9e0(Entity_40c9e0 *obj)
{
    unsigned int v = obj->flags;
    if (!(v & 0x4000) || (v & 0x2000000)) {
        v |= 0x200000;
        obj->flags = v;
    }
}
