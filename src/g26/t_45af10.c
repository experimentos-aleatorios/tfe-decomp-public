/*
 * probes/r_45af10/READABLE.c -- Clean C reconstruction of 0x0045af10 (54 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045af10..0x0045af50 (TU 26).
 * - Semantics: If arg is NULL return 0. If global g_00546af8 is set, try
 *   fn_470ef0(arg); if it returns non-NULL, call fn_471020 on it and return 1.
 *   Otherwise fall through to fn_45ae80(arg) and return its result.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00546af8;
extern void *__fastcall fn_470ef0(void *arg);
extern void __fastcall fn_471020(void *arg);
extern int __fastcall fn_45ae80(void *arg);

int __fastcall t_45af10(void *arg)
{
    void *p;

    if (arg == 0) {
        return 0;
    }

    if (g_00546af8 != 0) {
        p = fn_470ef0(arg);
        if (p != 0) {
            fn_471020(p);
            return 1;
        }
    }

    return fn_45ae80(arg);
}
