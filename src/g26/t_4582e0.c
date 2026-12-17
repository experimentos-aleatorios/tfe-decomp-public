/*
 * probes/r_4582e0/READABLE.c -- Clean C reconstruction of 0x004582e0 (27 B + 5 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004582e0..0x00458300 (TU 26).
 * - Semantics: If global flag at 0x00a8674c is not 1, call fn_46c6b0; then always
 *   call fn_46c630. Both callees are __fastcall with `this` in ECX; ECX is preserved
 *   across the conditional call via ESI.
 * - Inputs/outputs: `this` (ECX) passed to callees; no return value.
 * - Globals: g_00a8674c (int flag at 0x00a8674c).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a8674c;
extern void __fastcall fn_46c6b0(void *this);
extern void __fastcall fn_46c630(void *this);

void __fastcall t_4582e0(void *this)
{
    if (g_00a8674c != 1) {
        fn_46c6b0(this);
    }
    fn_46c630(this);
}
