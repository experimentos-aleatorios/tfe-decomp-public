/*
 * probes/r_459a60/READABLE.c -- Clean C reconstruction of 0x00459a60
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459a60..0x00459a90 (TU 26, GAME), 42 B code / 48 B span.
 * - Semantics: Reads `size` bytes via fn_45b140; if the returned count differs
 *   from `size`, reports "pcread error (%d/%d)" via fn_45b2b0 with args
 *   (0, format, got, size). Returns the count actually read.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int __stdcall fn_45b140(int size);
extern void __cdecl fn_45b2b0(int a, const char *fmt, int got, int want);
extern const char g_004b5e18[];

int __stdcall t_459a60(int size)
{
    int got;

    got = fn_45b140(size);
    if (got != size) {
        fn_45b2b0(0, g_004b5e18, got, size);
    }
    return got;
}
