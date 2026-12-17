/*
 * src/game/t_470e40.c -- Clean C reconstruction of 0x00470e40 (38 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470e40 (GAME / TU 30). Direct callers: 1.
 * - Semantics: __fastcall wrapper taking three 32-bit arguments (ECX, EDX, one
 *   stack argument, hence ret $4). It preserves the ECX argument across the
 *   first call in ESI, then issues two calls through the same module context at
 *   g_00a82cd8:
 *       fn_45b1c0(g_00a82cd8, edx_arg, 0);
 *       fn_45b140(g_00a82cd8, ecx_arg, stack_arg);
 *   Both helpers are __fastcall and pop their own stack argument; the wrapper
 *   itself pops the single stack argument passed to it (ret $4).
 * - Globals/functions use the auto-resolved external symbol convention:
 *   g_00a82cd8, fn_45b1c0, fn_45b140. No IAT imports or string literals.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span (38 B code), 0 differing bytes, 4 relocations,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern void *g_00a82cd8;
extern void __fastcall fn_45b1c0(void *ctx, int value, int flag);
extern void __fastcall fn_45b140(void *ctx, void *a, void *b);

void __fastcall t_470e40(void *a, int value, void *b)
{
    fn_45b1c0(g_00a82cd8, value, 0);
    fn_45b140(g_00a82cd8, a, b);
}
