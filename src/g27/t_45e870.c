/*
 * probes/r_45e870/READABLE.c -- Clean C reconstruction of 0x0045e870 (34 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045e870..0x0045e8a0 (TU 27, 3 direct callers).
 * - Semantics: Samples a random value r0 = fn_45e8a0(), computes
 *   limit = x + r0, then resamples r = fn_45e8a0() until r <= limit
 *   (unsigned compare), returning r. Effectively produces a random value
 *   not greater than x plus an initial random offset.
 * - Calling convention: __fastcall, ecx = x.
 * - Callee: fn_45e8a0() returns unsigned int in eax.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern unsigned int __fastcall fn_45e8a0(void);

unsigned int __fastcall t_45e870(unsigned int x)
{
    unsigned int limit;
    unsigned int r;

    limit = fn_45e8a0();
    limit = limit + x;
    r = fn_45e8a0();
    while (limit > r) {
        r = fn_45e8a0();
    }
    return r;
}
