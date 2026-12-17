/*
 * probes/r_41b210/READABLE.c -- Clean C reconstruction of 0x0041b210 (3 B code + 13 B align = 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b210..0x0041b220 (TU 11, leaf).
 * - Semantics: Returns constant 1 (mov $0x1,%al; ret).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 3/3 B code, 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

char __fastcall t_41b210(void)
{
    return 1;
}
