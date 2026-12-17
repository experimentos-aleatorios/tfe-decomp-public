/*
 * probes/r_45b2b0/READABLE.c -- Clean C reconstruction of 0x0045b2b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b2b0..0x0045b300 (71 B code / 80 B span, TU 26, GAME).
 * - Semantics: formats into a 256-byte stack buffer with fn_49cfc0(buf, a2, &a3),
 *   dispatches with fn_45b300(a1, buf, 1), and calls fn_45c480(-1) on failure.
 *   Returns 0.
 * - Calling convention: __cdecl wrapper; fn_49cfc0 is __cdecl, while fn_45b300
 *   and fn_45c480 are __fastcall.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern void __cdecl fn_49cfc0(char *dst, int fmt, int *argp);
extern int __fastcall fn_45b300(int ctx, char *buf, int flag);
extern void __fastcall fn_45c480(int a1);

int __cdecl t_45b2b0(int a1, int a2, int a3, int a4)
{
    char buf[256];

    fn_49cfc0(buf, a2, &a3);
    if (fn_45b300(a1, buf, 1) == 0) {
        fn_45c480(-1);
    }
    return 0;
}
