/*
 * probes/r_46b4f0/READABLE.c -- Clean C reconstruction of 0x0046b4f0 (79 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b4f0..0x0046b540 (TU 28).
 * - Semantics: __fastcall method on `this`. If the sound system global
 *   `g_00a8673c` is not initialized, returns 0. If debug/report flag
 *   `g_00a89300` is set, calls `fn_45b2b0(8, g_004b7eb4, g_004b7f68)`
 *   (reporting "LS_GetSoundPosition") and uses its return as the success gate;
 *   otherwise the gate is 1. If the gate is zero, returns 0. On success, calls
 *   `fn_46be80(this, &out)` to query the sound position and returns `out`.
 * - Globals: g_00a8673c, g_00a89300, g_004b7eb4, g_004b7f68.
 * - Callees: fn_45b2b0 (__cdecl, 3 args), fn_46be80 (__fastcall, this, int*).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00a8673c;
extern int g_00a89300;
extern const char g_004b7eb4[];
extern const char g_004b7f68[];

extern int __cdecl fn_45b2b0(int a, const char *b, const char *c);
extern void __fastcall fn_46be80(void *this_, int *out);

int __fastcall t_46b4f0(void *this_)
{
    int out;
    int ok;

    if (g_00a8673c == 0) {
        return 0;
    }
    if (g_00a89300 != 0) {
        ok = fn_45b2b0(8, g_004b7eb4, g_004b7f68);
    } else {
        ok = 1;
    }
    if (ok == 0) {
        return 0;
    }
    fn_46be80(this_, &out);
    return out;
}
