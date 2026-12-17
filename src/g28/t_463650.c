/*
 * probes/r_463650/READABLE.c -- Clean C reconstruction of 0x00463650
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00463650 (116 B code / 128 B span, TU 28, GAME)
 * - Semantics: Queries fn_464fd0(g_005e96e8); on failure returns 0. On
 *   success selects a buffer: uses global g_00a86160 when g_005e9cb4 is 0,
 *   otherwise builds a stack buffer via fn_45c880(buf, g_005e9ca4). If
 *   g_005e9da0 is 0, clears g_005e8edc. Calls fn_4636d0 on the selected
 *   buffer; if the buffer is not g_00a86160, destroys it via fn_45c900.
 *   Returns 1 on success.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_005e8edc;
extern int g_005e9cb4;
extern int g_005e9da0;
extern unsigned char g_005e9ca4[];
extern unsigned char g_005e96e8[];
extern unsigned char g_00a86160[];

extern int __fastcall fn_464fd0(void *p);
extern void __fastcall fn_45c880(void *dst, void *src);
extern void __fastcall fn_45c900(void *p);
extern void __fastcall fn_4636d0(void *p);

int __fastcall t_463650(void)
{
    unsigned char buf[0x5ac];
    void *p;

    if (fn_464fd0(g_005e96e8) == 0)
        return 0;

    if (g_005e9cb4 == 0)
        p = g_00a86160;
    else {
        fn_45c880(buf, g_005e9ca4);
        p = buf;
    }

    if (g_005e9da0 == 0)
        g_005e8edc = 0;

    fn_4636d0(p);

    if (p != g_00a86160)
        fn_45c900(p);

    return 1;
}
