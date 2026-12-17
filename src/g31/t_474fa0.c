/*
 * probes/r_474fa0/READABLE.c -- Clean C reconstruction of 0x00474fa0 (30 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00474fa0..0x00474fc0 (TU 31, 30 B code / 32 B span).
 * - Semantics: Stores -1 into *arg (fastcall 2nd param, EDX), then calls
 *   fn_4752c0(&g_00a81da0). If the call returns NULL, returns the string
 *   "symbol not found" (0x004bd92c); otherwise returns (char*)ret + 0x14.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (32 B, 0 differing), verify.py --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

extern void *g_00a81da0;
extern const char g_004bd92c[];
extern void *__stdcall fn_4752c0(void *a);

const char *__fastcall t_474fa0(void *unused, void *arg)
{
    void *ret;

    *(int *)arg = -1;
    ret = fn_4752c0(&g_00a81da0);
    if (ret == 0) {
        return g_004bd92c;
    }
    return (const char *)ret + 0x14;
}
