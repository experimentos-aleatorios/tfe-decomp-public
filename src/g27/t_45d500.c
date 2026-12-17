/*
 * probes/r_45d500/READABLE.c -- clean C reconstruction of 0x0045d500 (7 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d500..0x0045d507 (TU 27, GAME region). 7 B of code
 *   followed by 9 B of NOP alignment padding.
 * - Disassembly: `mov %ecx,0xa86004 ; ret` -- a leaf fastcall setter. The single
 *   integer argument (passed in ECX by the __fastcall calling convention) is
 *   written to the 32-bit global at 0x00a86004.
 * - Semantics: g_00a86004 = value; no return value, no side effects besides the
 *   store. Three direct callers in the binary use it to publish that dword.
 * - Callees / IAT imports / string literals: none.
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py -> RESULT: PASS (differing=0, 1 reloc), lawcheck
 *   --strict-code -> CLEAN, verify.py --plant -> PLANT OK.
 */

extern int g_00a86004;

void __fastcall t_45d500(int value)
{
    g_00a86004 = value;
}
