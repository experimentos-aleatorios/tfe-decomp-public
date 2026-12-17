/*
 * src/g00/t_41ae40.c -- Clean C reconstruction of 0x0041ae40 (79 B code + 1 B align = 80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ae40 (TU 11, GAME), leaf function with 63 direct callers.
 * - Semantics: fastcall integer square-root helper. For x <= 2 it returns x directly.
 *   Otherwise it left-shifts the unsigned argument by 2 until one of the top bits
 *   (mask 0xb0000000) is set, then performs (16 - shift) iterations of a restoring
 *   square-root step: consume two leading bits of the shifted input into the
 *   remainder, try candidate (2*root+1), and subtract it when it fits. The
 *   accumulated `root` is returned as an int.
 * - No globals, callees, IAT imports, or string literals are referenced.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 */

int __fastcall t_41ae40(int x)
{
    unsigned int v, rem, root, oldv, cmp;
    int shift, iters;

    if (x <= 2) return x;

    v = (unsigned int)x;
    rem = 0;
    root = 0;
    shift = 0;
    while ((v & 0xb0000000u) == 0) { v <<= 2; shift++; }
    iters = 16 - shift;

    if (iters > 0) {
        do {
            oldv = v;
            root += root;
            rem <<= 2;
            rem |= oldv >> 30;
            cmp = root + root + 1;
            v <<= 2;
            if (rem >= cmp) { root++; rem -= cmp; }
        } while (--iters != 0);
    }
    return (int)root;
}
