/*
 * probes/r_43afd0/READABLE.c -- Clean C reconstruction of 0x0043afd0 (31 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043afd0..0x0043aff0 (TU 20).
 * - Semantics: Iterates i from 0 to g_004c6498-1, calling fn_43c470(i) for each index.
 *   The count global is reloaded after each call.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned int g_004c6498;
extern void __fastcall fn_43c470(unsigned int idx);

void __fastcall t_43afd0(void)
{
    unsigned int i;

    for (i = 0; i < g_004c6498; i++) {
        fn_43c470(i);
    }
}
