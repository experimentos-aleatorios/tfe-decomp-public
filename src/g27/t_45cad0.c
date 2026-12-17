/*
 * probes/r_45cad0/READABLE.c -- Clean C reconstruction of 0x0045cad0 (40 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045cad0..0x0045cb00 (TU 27).
 * - Semantics: If `obj` is the global object at 0x00a86160, call fn_45c860().
 *   If `arg` is NULL return 0; otherwise call fn_472d00(obj, arg) and return its result.
 * - Calling convention: __fastcall (ecx=obj, edx=arg).
 * - Callees: fn_45c860 (0x0045c860), fn_472d00 (0x00472d00).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned char g_00a86160;

extern void __fastcall fn_45c860(void);
extern int __fastcall fn_472d00(void *obj, void *arg);

int __fastcall t_45cad0(void *obj, void *arg)
{
    if (obj == &g_00a86160) {
        fn_45c860();
    }
    if (arg == 0) {
        return 0;
    }
    return fn_472d00(obj, arg);
}
