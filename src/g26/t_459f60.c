/*
 * probes/r_459f60/READABLE.c -- Clean C reconstruction of 0x00459f60 (11 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459f60..0x00459f6a (GAME / TU 26, leaf, 1 caller).
 * - Semantics: Sets global dword at 0x00546ae4 to 1 and returns 1
 *   (mov eax,1 / mov [0x546ae4],eax / ret codegen idiom).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_00546ae4;

int __fastcall t_459f60(void)
{
    return (g_00546ae4 = 1);
}
