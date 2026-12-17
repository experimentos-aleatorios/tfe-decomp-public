/*
 * probes/r_47de20/cand.c -- Clean C reconstruction of 0x0047de20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047de20..0x0047de7f (95 B code / 96 B span, TU 48, GAME).
 * - Semantics: Initializes three local output slots to zero and issues three calls to
 *   fn_47de80, each passing a global handle, one caller argument, and the slot address.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a84244;
extern int g_00a84150;
extern int g_00a842bc;

extern void __fastcall fn_47de80(void *ctx, int arg, int handle, int *out);

void __fastcall t_47de20(void *ctx, int a2, int a3, int a4, int a5, int a6)
{
    int out0;
    int out1;
    int out2;

    out0 = 0;
    out1 = 0;
    out2 = 0;

    fn_47de80(ctx, a4, g_00a84244, &out0);
    fn_47de80((void *)a2, a5, g_00a84150, &out1);
    fn_47de80((void *)a3, a6, g_00a842bc, &out2);
}
