/*
 * probes/r_464fa0/cand.c -- Clean C reconstruction of 0x00464fa0 (48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464fa0..0x00464fd0 (TU 28, GAME).
 * - Semantics: Returns 1 if already initialized (g_005f1610 set). Otherwise
 *   calls fn_479c46 with two callback/data pointers; on failure returns 0,
 *   on success sets g_005f1610 to 1 and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_005f1610;
extern int __stdcall fn_479c46(void *, void *);
extern unsigned char g_00464db0[];
extern unsigned char g_00464f40[];

int __fastcall t_464fa0(void)
{
    if (g_005f1610)
        return 1;

    if (fn_479c46(g_00464db0, g_00464f40))
        return 0;

    g_005f1610 = 1;
    return 1;
}
