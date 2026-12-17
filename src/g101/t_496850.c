/*
 * src/g00/t_496850.c -- Clean C reconstruction of 0x00496850 (10 B + 6 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496850..0x00496860 (TU 101).
 * - Semantics: forwards the second fastcall argument (EDX) to the cdecl helper
 *   fn_49d140 (0x0049d140) via the stack; the first fastcall argument (ECX)
 *   is unused.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: built=16 B, target span=16 B, 0 differing bytes,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern void __cdecl fn_49d140(int arg);

void __fastcall t_496850(int first, int second)
{
    fn_49d140(second);
}
