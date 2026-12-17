/*
 * probes/r_46da10/READABLE.c -- Clean C reconstruction of 0x0046da10 (55 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046da10..0x0046da47 (TU 28, GAME).
 * - Semantics: If g_00a84288 is set, calls fn_46d690(), then iterates
 *   g_00a84240 entries in the 16-byte stride array at g_00a82cec, calling
 *   fn_45ee00 on each entry's first dword.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 55 B code, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Entry10 {
    int field0;
    int pad1;
    int pad2;
    int pad3;
} Entry10; /* sizeof == 0x10 */

extern int g_00a84288;
extern int g_00a84240;
extern Entry10 g_00a82cec[];

extern void __fastcall fn_46d690(void);
extern void __fastcall fn_45ee00(int arg);

void __fastcall t_46da10(void)
{
    int i;

    if (g_00a84288 == 0)
        return;

    fn_46d690();

    for (i = 0; i < g_00a84240; i++) {
        fn_45ee00(g_00a82cec[i].field0);
    }
}
