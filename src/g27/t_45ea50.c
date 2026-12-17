/*
 * probes/r_45ea50/READABLE.c -- Clean C reconstruction of 0x0045ea50 (53 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ea50..0x0045ea90 (TU 27, GAME).
 * - Semantics: Early-out returning 1 if g_00546b44 is set. Otherwise calls
 *   fn_45ea90 with g_004b6ae0, zeroes 1600 dwords at g_00a84700, calls
 *   fn_458300, and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00546b44;
extern int g_004b6ae0;
extern int g_00a84700[1600];

extern void __fastcall fn_45ea90(void *p);
extern void __fastcall fn_458300(void);

int __fastcall t_45ea50(void)
{
    if (g_00546b44)
        return 1;

    fn_45ea90((void *)g_004b6ae0);

    {
        int i;
        for (i = 0; i < 1600; i++)
            g_00a84700[i] = 0;
    }

    fn_458300();
    return 1;
}
