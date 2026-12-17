/*
 * probes/r_420200/READABLE.c -- Clean C reconstruction of 0x00420200 (47 B + 1 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00420200..0x0042022f (TU 12, leaf).
 * - Semantics: Inspects a struct pointed to by ecx: if bit 0x1000 of the dword at offset
 *   0x248 is clear returns 0; otherwise reads the dword at offset 0x24c and returns 2 if
 *   bit 0x2000000 is set, else combines (value & 0x4000000) | 0x2000000 and shrinks
 *   by 25 bits.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    unsigned char pad[0x248];
    unsigned int flags1;
    unsigned int flags2;
} Obj;

int __fastcall t_420200(Obj *obj)
{
    if (obj->flags1 & 0x1000) {
        unsigned int v = obj->flags2;
        if (v & 0x2000000)
            return 2;
        return ((v & 0x4000000) | 0x2000000) >> 25;
    }
    return 0;
}