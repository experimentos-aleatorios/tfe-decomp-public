/*
 * probes/r_4645e0/READABLE.c -- Clean C reconstruction of 0x004645e0 (42 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004645e0..0x00464610 (TU 28, GAME).
 * - Semantics: three small functions in a contiguous 48-byte span.
 *   0x4645e0: __fastcall thunk; loads ECX = &g_005ea388 and tail-jumps to fn_4641c0.
 *   0x4645f0: __cdecl wrapper; pushes &t_464600 and calls fn_49cf30 (atexit-like registration).
 *   0x464600: __cdecl callback; loads ECX = &g_005ea388 and tail-jumps to fn_464200.
 * - Globals: g_005ea388 is an external object at 0x005ea388.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (built=48, target_code=42, target_span=48, differing=0),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern unsigned char g_005ea388;
extern void __fastcall fn_4641c0(unsigned char *p);
extern void __fastcall fn_464200(unsigned char *p);
extern void __cdecl fn_49cf30(void (__cdecl *func)(void));

void __cdecl t_464600(void);

void __fastcall t_4645e0(void)
{
    fn_4641c0(&g_005ea388);
}

void __cdecl t_4645f0(void)
{
    fn_49cf30(t_464600);
}

void __cdecl t_464600(void)
{
    fn_464200(&g_005ea388);
}
