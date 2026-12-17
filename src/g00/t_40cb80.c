/*
 * probes/r_40cb80/READABLE.c -- Clean C reconstruction of 0x0040cb80
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040cb80..0x0040cc2f (175 B code / 176 B span).
 * - Semantics: Classifies a masked flag value into an index 1..6 (or 0).
 *   Masks `flags` with 0x140081; when `flag` is nonzero, matches against a
 *   set of combined-mask values, otherwise matches against single-bit/subset
 *   values. Returns the matched class index, or 0 if no match.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

int __fastcall t_40cb80(unsigned int flags, int flag)
{
    flags &= 0x140081u;
    if (flag != 0) {
        if (flags == 0x140080u)
            return 1;
        if (flags == 0x140001u)
            return 2;
        if (flags == 0x100081u)
            return 3;
        if (flags == 0x00040081u)
            return 4;
        if (flags == 0x140000u)
            return 5;
        if (flags == 0x100080u)
            return 6;
    } else {
        if (flags == 0x00000001u)
            return (int)flags;
        if (flags == 0x00000080u)
            return 2;
        if (flags == 0x00040000u)
            return 3;
        if (flags == 0x00100000u)
            return 4;
        if (flags == 0x00000081u)
            return 5;
        if (flags == 0x00040001u)
            return 6;
    }
    return 0;
}
