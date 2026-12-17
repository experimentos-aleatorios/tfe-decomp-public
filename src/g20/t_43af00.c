/*
 * probes/r_43af00/READABLE.c -- Clean C reconstruction of 0x0043af00 (59 B + 5 B align = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043af00..0x0043af40 (TU 20, GAME).
 * - Semantics: Clears global flag g_00a2da58, initializes the object at
 *   g_00a5c680 via __fastcall calls fn_4585e0/fn_458630 (ecx = &g_00a5c680),
 *   then calls fn_438d60. If fn_438d60 returns 0 (AX == 0), returns 0.
 *   Otherwise calls fn_439530 and fn_438c00, then returns 1.
 * - Globals: g_00a2da58 (int flag/state), g_00a5c680 (object passed by address in ecx).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a2da58;
extern void *g_00a5c680;

extern void __fastcall fn_4585e0(void *ecx);
extern void __fastcall fn_458630(void *ecx);
extern short __cdecl fn_438d60(void);
extern void __cdecl fn_439530(void);
extern void __cdecl fn_438c00(void);

int __cdecl t_43af00(void)
{
    g_00a2da58 = 0;
    fn_4585e0(&g_00a5c680);
    fn_458630(&g_00a5c680);
    if (fn_438d60() == 0) {
        return 0;
    }
    fn_439530();
    fn_438c00();
    return 1;
}
