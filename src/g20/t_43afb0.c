/*
 * probes/r_43afb0/READABLE.c -- Clean C reconstruction of 0x0043afb0 (31 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043afb0..0x0043afcf (TU 20, GAME).
 * - Semantics: Iterates i = 0..g_004c6498-1, calling fn_43efb0(i) for each index.
 *   The loop bound is reloaded from g_004c6498 after each call.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/31 B (32 B span), 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned int g_004c6498;
extern void __fastcall fn_43efb0(unsigned int index);

void __fastcall t_43afb0(void)
{
    unsigned int i;

    for (i = 0; i < g_004c6498; i++) {
        fn_43efb0(i);
    }
}
