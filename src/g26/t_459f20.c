/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459f20..0x00459f34 (20 B code / 32 B span).
 * - Semantics: Fastcall wrapper that forwards (ecx, edx, stack arg) to
 *   fn_464520 with a fixed global object at 0x005ea388 as the this pointer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern void __fastcall fn_464520(void *self, void *a2, void *a3, void *a4, void *a5);
extern char g_005ea388[];

void __fastcall t_459f20(void *a1, void *a2, void *a3)
{
    fn_464520(g_005ea388, a2, a1, a2, a3);
}
