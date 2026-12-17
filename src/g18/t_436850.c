/*
 * probes/r_436850/READABLE.c -- Clean C reconstruction of 0x00436850 (10 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00436850..0x00436859 (TU 18, GAME).
 * - Semantics: Null-guarded tail-call trampoline: if ECX (p) is non-null,
 *   tail-jump to fn_409ca0 forwarding p; otherwise return immediately.
 * - Inputs: p in ECX (__fastcall first arg). Outputs: none (void).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B (10 B code), 0 differing bytes, lawcheck CLEAN, PLANT OK.
 */

extern void __fastcall fn_409ca0(void *p);

void __fastcall t_436850(void *p)
{
    if (p)
        fn_409ca0(p);
}
