/*
 * probes/r_470940/READABLE.c -- Clean C reconstruction of 0x00470940
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470940..0x004709d0 (145 B code / 160 B span)
 * - Semantics: Calls fn_45e7e0(g_007a09bc). If g_00a866d4 is zero and key
 *   0x2c is held, finds the next available "shot%03d.TGA" filename by
 *   probing existence via fn_45af10, takes a screenshot via fn_46f150,
 *   flushes via fn_46b280, then waits for key 0x2c release. Returns 0.
 * - Globals: g_007a09bc (context ptr), g_00a866d4 (guard flag),
 *   g_004b7520 ("shot%03d.TGA" format string).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern void *g_007a09bc;
extern int g_00a866d4;
extern const char g_004b7520[];

extern void __fastcall fn_45e7e0(void *ecx);
extern int __fastcall fn_4582e0(int ecx);
extern int __fastcall fn_45af10(void *ecx);
extern void __fastcall fn_46b280(void);
extern void __fastcall fn_46c6b0(void);
extern void __fastcall fn_46f150(void *ecx, int edx, int a, int b);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

int __fastcall t_470940(void)
{
    char buf[256];
    int i;

    fn_45e7e0(g_007a09bc);

    if (g_00a866d4 != 0)
        return 0;

    if (fn_4582e0(0x2c) == 0)
        return 0;

    i = 0;
    while (1) {
        fn_49c8f0(buf, g_004b7520, i);
        if (fn_45af10(buf) == 0)
            break;
        i++;
    }

    fn_46f150(buf, (int)g_007a09bc, 0, 0);
    fn_46b280();

    while (fn_4582e0(0x2c)) {
        fn_46c6b0();
    }

    return 0;
}
