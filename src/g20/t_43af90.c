/*
 * probes/r_43af90/READABLE.c -- Clean C reconstruction of 0x0043af90 (31 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043af90..0x0043afb0 (TU 20, GAME).
 * - Semantics: Iterates i = 0..g_004c6498-1 and calls fn_43b180(i) for each index.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 31 B code, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern unsigned int g_004c6498;
extern void __fastcall fn_43b180(unsigned int idx);

void __fastcall t_43af90(void)
{
    unsigned int i;

    for (i = 0; i < g_004c6498; i++) {
        fn_43b180(i);
    }
}
