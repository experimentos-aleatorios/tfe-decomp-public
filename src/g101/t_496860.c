/*
 * src/game/t_496860.c -- Clean C reconstruction of 0x00496860 (12 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496860, a 12-byte __fastcall forwarding thunk in GAME / TU 101.
 * - Semantics: passes its EDX-held argument to fn_49d1f0 (0x0049d1f0) as the
 *   sole __cdecl stack argument. The wrapper itself takes three __fastcall
 *   arguments (one in ECX, one in EDX, one on the stack); the unused ECX and
 *   stack arguments are ignored, and `ret 4` discards the caller's stack slot.
 * - No globals, strings, or IAT imports are involved.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern void __cdecl fn_49d1f0(int value);

void __fastcall t_496860(int first, int second, int third)
{
    (void)first;
    (void)third;
    fn_49d1f0(second);
}
