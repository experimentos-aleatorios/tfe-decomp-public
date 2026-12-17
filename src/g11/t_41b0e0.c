/*
 * probes/r_41b0e0/cand.c -- Clean C reconstruction of 0x0041b0e0 (196 B + 12 B align = 208 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b0e0..0x0041b1b0 (TU 11, GAME).
 * - Semantics: Calls fn_458300, then calls fn_458320 on 8 globals at
 *   0x00a5c640..0x00a5c65c (and once more on the last), calls fn_41b1b0,
 *   repeats the 8 fn_458320 calls, then tail-calls fn_458300.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * EXTRA_FLAGS: /nologo /Gr /O2 /Oy- /c
 */

extern int g_00a5c640;
extern int g_00a5c644;
extern int g_00a5c648;
extern int g_00a5c64c;
extern int g_00a5c650;
extern int g_00a5c654;
extern int g_00a5c658;
extern int g_00a5c65c;

extern void __fastcall fn_458300(void);
extern void __fastcall fn_458320(int arg);
extern void __fastcall fn_41b1b0(void);

void __fastcall t_41b0e0(void)
{
    fn_458300();

    fn_458320(g_00a5c640);
    fn_458320(g_00a5c644);
    fn_458320(g_00a5c648);
    fn_458320(g_00a5c64c);
    fn_458320(g_00a5c650);
    fn_458320(g_00a5c654);
    fn_458320(g_00a5c658);
    fn_458320(g_00a5c65c);
    ((void (__fastcall *)(void))fn_458320)();

    fn_41b1b0();

    fn_458320(g_00a5c640);
    fn_458320(g_00a5c644);
    fn_458320(g_00a5c648);
    fn_458320(g_00a5c64c);
    fn_458320(g_00a5c650);
    fn_458320(g_00a5c654);
    fn_458320(g_00a5c658);
    fn_458320(g_00a5c65c);

    ((void (__fastcall*)(void))fn_458300)();
}
