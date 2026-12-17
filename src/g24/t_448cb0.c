/*
 * probes/r_448cb0/cand.c -- Clean C reconstruction of 0x00448cb0 (46 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00448cb0..0x00448ce0 (TU 24, GAME).
 * - Semantics: Initializes a subsystem by calling fn_458350 with two data pointers/sizes,
 *   then fn_458340, fn_458300(0), fn_458470(0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char g_004c64d0[];
extern unsigned char g_004c64f2[];

extern void __fastcall fn_458350(void *a, unsigned int b, void *c, unsigned int d);
extern int __fastcall fn_458340(void);
extern void __fastcall fn_458300(int a);
extern int __fastcall fn_458470(int a);

extern void __fastcall fn_448ce0(void);

void __fastcall t_448cb0(void)
{
    fn_458350(g_004c64d0, 0x22u, g_004c64f2, 0x22u);
    fn_458340();
    fn_458300(0);
    fn_458470(0);
    fn_448ce0();
}
