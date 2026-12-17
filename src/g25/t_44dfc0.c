/*
 * probes/r_44dfc0/READABLE.c -- Clean C reconstruction of 0x0044dfc0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044dfc0 (TU 25, GAME), 68 B code / 80 B span.
 * - Semantics: Iterates over g_004c651c entries in g_00a2d660, calling
 *   fn_44df70 on each (reloading count each iteration). Then, if g_00a2fac0
 *   is non-null and its flag bit 0x02000000 at offset 0x248 is clear, calls
 *   fn_44df70 on it.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Obj44 {
    char pad0[0x248];
    unsigned int flags248;
} Obj44;

extern int g_004c651c;
extern Obj44 *g_00a2d660[];
extern Obj44 *g_00a2fac0;

extern void __fastcall fn_44df70(Obj44 *obj);

void __fastcall t_44dfc0(void)
{
    int i;
    int count;

    count = g_004c651c;
    for (i = 0; i < count; i++) {
        fn_44df70(g_00a2d660[i]);
        count = g_004c651c;
    }

    if (g_00a2fac0 != 0 && !(g_00a2fac0->flags248 & 0x2000000)) {
        fn_44df70(g_00a2fac0);
    }
}
