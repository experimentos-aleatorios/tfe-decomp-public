/*
 * probes/r_471260/READABLE.c -- clean C reconstruction of 0x00471260 (10 B + 6 B align)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471260..0x0047126A (TU 30); 10 B of code followed by
 *   6 alignment nops (0x90). Single direct caller: 0x0049xxxx-side shim dispatch.
 * - Semantics: a thin forwarding wrapper. The caller passes one argument in ECX
 *   (__fastcall), and the wrapper hands that same pointer to the __cdecl routine
 *   at 0x0049e8b0 as its single stack argument, then cleans the argument slot
 *   (`add esp, 4`) and returns. No locals, no globals, no return value.
 * - Generated shape: `push ecx` / `call 0x49e8b0` / `add esp, 4` / `ret`.
 *   MSVC pushes ECX directly as the outgoing stack argument, which is exactly
 *   what the target instruction stream shows -- no extra moves needed.
 * - Callee at 0x0049e8b0 is declared __cdecl so the wrapper (not the callee)
 *   owns stack cleanup, matching the `add esp, 4` in the target.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 0 differing bytes over the 16 B span (differing=0),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

/* Opaque payload that the shim forwards verbatim; layout is irrelevant here. */
typedef struct ForwardedArg ForwardedArg;

extern void __cdecl fn_49e8b0(ForwardedArg *arg);

void __fastcall t_471260(ForwardedArg *arg)
{
    fn_49e8b0(arg);
}
