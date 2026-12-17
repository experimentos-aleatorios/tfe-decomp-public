/*
 * probes/r_458340/READABLE.c -- Clean C reconstruction of PC.EXE @ 0x00458340
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458340..0x00458346 (6 B code / 16 B span incl. 10 B NOP align).
 * - Semantics: Leaf constant-return stub: sets EAX = 1 and returns (mov eax,1 ; ret).
 *   No arguments, no callees, no IAT imports, no strings, no globals.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

int __fastcall t_458340(void)
{
    return 1;
}