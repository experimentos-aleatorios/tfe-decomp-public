/*
 * probes/r_4713c0/READABLE.c -- Clean C reconstruction of 0x004713c0 (18 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004713c0..0x004713d2 (TU 30, 18 B code + 14 B align NOPs).
 * - Semantics: __fastcall wrapper that forwards ECX, EDX, and a 4-byte stack arg
 *   to callee fn_4a3d60 (0x004a3d60, __cdecl). It pushes the stack arg, EDX, ECX,
 *   calls, adds 12 to clean the callee args, and returns 4 to clean the caller's
 *   stack argument.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __cdecl fn_4a3d60(void *a, void *b, void *c);

void __fastcall t_4713c0(void *ecx, void *edx, void *arg)
{
    fn_4a3d60(ecx, edx, arg);
}
