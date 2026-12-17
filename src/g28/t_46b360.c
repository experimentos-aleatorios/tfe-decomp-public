/*
 * probes/r_46b360/READABLE.c -- Clean C reconstruction of 0x0046b360 (90 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b360..0x0046b3c0 (TU 28, GAME).
 * - Semantics: If g_00a89300 is nonzero, calls fn_45b2b0(8, g_004b7eb4, g_004b7ef8)
 *   and uses its return as the success flag; otherwise treats as success. On success
 *   and non-null p, calls fn_46b440(p, 0), fn_46bdf0(p), frees child pointer at p+0x28
 *   if present via fn_45ee00, frees p, and decrements g_00a86734.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

extern int g_00a89300;
extern int g_00a86734;
extern const char g_004b7eb4[];
extern const char g_004b7ef8[];

extern int __cdecl fn_45b2b0(int level, const char *a, const char *b);
extern void __fastcall fn_45ee00(void *p);
extern void __fastcall fn_46b440(void *p, int a);
extern void __fastcall fn_46bdf0(void *p);

void __fastcall t_46b360(void *p)
{
    int ok;

    if (g_00a89300 != 0) {
        ok = fn_45b2b0(8, g_004b7eb4, g_004b7ef8);
    } else {
        ok = 1;
    }

    if (ok != 0) {
        if (p != 0) {
            fn_46b440(p, 0);
            fn_46bdf0(p);
            if (((void **)p)[10] != 0) {
                fn_45ee00(((void **)p)[10]);
            }
            fn_45ee00(p);
            g_00a86734--;
        }
    }
}
