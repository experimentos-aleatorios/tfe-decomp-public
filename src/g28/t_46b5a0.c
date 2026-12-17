/*
 * probes/r_46b5a0/READABLE.c -- Clean C reconstruction of 0x0046b5a0 (12 B + 4 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b5a0..0x0046b5b0 (TU 28, GAME).
 * - Semantics: Thin thunk/forwarder to fn_45b2b0. The single fastcall argument
 *   (received in ECX) is forwarded as the SECOND argument of fn_45b2b0, while a
 *   constant 0x13 (19) is supplied as the FIRST argument. fn_45b2b0 uses the cdecl
 *   calling convention, so this wrapper pops the 8-byte argument area with `add esp, 8`.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

extern void __cdecl fn_45b2b0(int a, int b);

void __fastcall t_46b5a0(int a)
{
    fn_45b2b0(0x13, a);
}
