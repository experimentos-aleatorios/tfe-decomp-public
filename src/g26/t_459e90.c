/*
 * probes/r_459e90/READABLE.c -- Clean C reconstruction of PC.EXE 0x00459e90
 * (12 B code + 4 B alignment = 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459e90..0x00459e9c (GAME / TU 26), 2 direct callers.
 * - Semantics: fixed-context forwarding thunk.  Calls fn_4643a0 (0x004643a0)
 *   with the .data context block at 0x005ea388 as its first __fastcall (ECX)
 *   argument.  This function's own two register arguments are forwarded
 *   unchanged: the EDX argument passes straight through as the callee's
 *   second argument, and the ECX argument is pushed on the stack as the
 *   callee's third argument -- a slot the callee cleans up with its `ret 4`,
 *   which is why this function ends with a plain `ret`.
 * - Globals/callees: g_005ea388 (.data block), fn_4643a0.  No IAT imports,
 *   no string references.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 12/12 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

/* .data context block handed to the callee as its fixed first argument. */
extern char g_005ea388[];

extern void __fastcall fn_4643a0(void *ctx, int arg2, void *arg3);

void __fastcall t_459e90(void *arg1, int arg2)
{
    fn_4643a0(g_005ea388, arg2, arg1);
}
