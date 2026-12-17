/*
 * probes/r_46fc00/READABLE.c -- Clean C reconstruction of 0x0046fc00 (40 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046fc00..0x0046fc30 (TU 30, GAME).
 * - Semantics: Inserts a texture handle into the 3DFX texture cache. If handle is
 *   NULL, returns -1. Calls fn_47eb30(handle); on negative result logs
 *   "C3DFX_TexCacheInsertTexture, handle=%ld" via fn_45b2b0(0, fmt, result)
 *   and still returns the negative result.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 40 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int __fastcall fn_47eb30(void *handle);
extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern const char g_004b8bdc[];

int __fastcall t_46fc00(void *handle)
{
    int result;

    if (handle == 0) {
        return -1;
    }

    result = fn_47eb30(handle);
    if (result < 0) {
        fn_45b2b0(0, g_004b8bdc, result);
    }
    return result;
}
