/*
 * probes/r_4354f0/READABLE.c -- Clean C reconstruction of 0x004354f0 (55 B + 9 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004354f0..0x00435530 (TU 18).
 * - Semantics: Counts set bits in specific positions of the two bytes of a
 *   16-bit flag word passed in ECX. Tests CH bits 0x10,0x40,0x80,0x20 then
 *   CL bits 0x10,0x40,0x80,0x20, incrementing the return value for each set bit.
 * - Inputs: ECX = flags (low 16 bits used; CH/CL byte tests).
 * - Output: EAX = count of matching bits set.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

int __fastcall t_4354f0(unsigned int flags)
{
    int count;

    count = 0;
    if (flags & 0x1000)
        count = 1;
    if (flags & 0x4000)
        count++;
    if (flags & 0x8000)
        count++;
    if (flags & 0x2000)
        count++;
    if (flags & 0x0010)
        count++;
    if (flags & 0x0040)
        count++;
    if (flags & 0x0080)
        count++;
    if (flags & 0x0020)
        count++;
    return count;
}
