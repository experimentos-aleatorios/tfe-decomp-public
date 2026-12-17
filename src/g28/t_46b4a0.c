/*
 * probes/r_46b4a0/READABLE.c -- Clean C reconstruction of 0x0046b4a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b4a0..0x0046b4f0 (67 B code / 80 B span, TU 28).
 * - Semantics: Checks global 0x00a8673c; if zero returns 0. If global 0x00a89300
 *   is set, calls fn_45b2b0(8, "LS_InitDirectSound", "LS_GetSoundStatus") and
 *   proceeds only if it returns nonzero. On success, returns fn_46be40(self).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a8673c;
extern int g_00a89300;
extern const char g_004b7eb4[];
extern const char g_004b7f54[];
extern int __cdecl fn_45b2b0(int, const char *, const char *);
extern int __fastcall fn_46be40(void *self);

int __fastcall t_46b4a0(void *self)
{
    int ok;

    if (g_00a8673c == 0) {
        return 0;
    }

    if (g_00a89300 != 0) {
        ok = fn_45b2b0(8, g_004b7eb4, g_004b7f54);
    } else {
        ok = 1;
    }

    if (ok == 0) {
        return 0;
    }

    return fn_46be40(self);
}
