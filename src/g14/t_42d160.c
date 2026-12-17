/*
 * probes/r_42d160/READABLE.c -- Clean C reconstruction of 0x0042d160 (11 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d160 (GAME / TU 14, leaf, 10 direct callers).
 * - Semantics: Loads dword flags at (ecx), masks to low byte (and 0xff),
 *   tests bit 0 (and 1); returns 1 if set, 0 otherwise.
 * - Inputs: ECX = pointer to struct with flags at offset 0; returns 0/1 in EAX.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Shape: the explicit branch blocks the optimizer from folding the two
 *   masks into a single `and 1`, preserving the `and 0xff / and 1` pair.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct FlagsHolder {
    unsigned int flags;
} FlagsHolder;

int __fastcall t_42d160(const FlagsHolder *p)
{
    unsigned int low = p->flags & 0xff;
    if (low & 1)
        return 1;
    return 0;
}
