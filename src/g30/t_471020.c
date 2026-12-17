/*
 * probes/r_471020/READABLE.c -- Clean C reconstruction of 0x00471020 (24 B + 8 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471020..0x00471040 (TU 30, 24 B code, 32 B span).
 * - Semantics: If the input pointer is non-null and points to the value 1,
 *   clear it to 0 and return 1; otherwise return 0. Acts as a simple
 *   try-consume/test-and-clear predicate on an integer state slot.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

int __fastcall t_471020(int *p)
{
    if (p != 0 && *p == 1) {
        *p = 0;
        return 1;
    }
    return 0;
}
