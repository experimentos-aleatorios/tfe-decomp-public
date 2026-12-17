/*
 * probes/r_499430/READABLE.c -- Clean C reconstruction of 0x00499430
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499430..0x00499467 (TU 101, 55 B code / 64 B span).
 * - Semantics: for i in [start, end), calls fn_4969e0(a1, start-1, a1, i, 1, a2).
 *   The loop-invariant value (start - 1) is hoisted by the optimizer into a
 *   register and spilled once into the outgoing argument area, matching the
 *   original's dead-looking stack-slot store.
 * - Calling convention: __fastcall, two register args and two stack args
 *   (callee pops 8 bytes via ret 0x8).
 * - Callee: 0x004969e0 (fn_4969e0), __fastcall, 6 effective args.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT PASS (64/64 B, 0 differing), lawcheck
 *   --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern void __fastcall fn_4969e0(int a1, int a2, int a3, int a4, int a5, int a6);

void __fastcall t_499430(int a1, int a2, int start, int end)
{
    int i;

    for (i = start; i < end; i++)
        fn_4969e0(a1, start - 1, a1, i, 1, a2);
}
