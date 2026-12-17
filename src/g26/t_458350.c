/*
 * probes/r_458350/cand.c -- Clean C reconstruction of 0x00458350 (45 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458350..0x0045837d (TU 26, GAME).
 * - Semantics: __fastcall setter taking 4 int args (ecx, edx, stack0, stack1);
 *   stores them into globals at 0x534a04/08/0c/10 and sets 0x534a18 = 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char *g_00534a04;
extern unsigned char *g_00534a08;
extern unsigned char *g_00534a0c;
extern unsigned char *g_00534a10;
extern int g_00534a18;

int __fastcall t_458350(unsigned char *a, unsigned char *b, unsigned char *c, unsigned char *d)
{
    g_00534a08 = a;
    g_00534a10 = b;
    g_00534a18 = 1;
    g_00534a04 = c;
    g_00534a0c = d;
    return 1;
}
