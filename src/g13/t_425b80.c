/*
 * probes/r_425b80/READABLE.c -- Clean C reconstruction of 0x00425b80 (39 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425b80..0x00425bab (TU 13, GAME).
 * - Semantics: Adds three globals (0x00546c38, 0x00546c3c, 0x00546c40) into the three
 *   int fields (offsets 0, 4, 8) of the struct pointed to by `ecx` (fastcall).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 39/39 B code, 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;

typedef struct S {
    int a;
    int b;
    int c;
} S;

void __fastcall t_425b80(S *p)
{
    p->a += g_00546c38;
    p->b += g_00546c3c;
    p->c += g_00546c40;
}
