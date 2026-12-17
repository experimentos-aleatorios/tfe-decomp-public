/*
 * probes/r_466dd0/READABLE.c -- Clean C reconstruction of 0x00466dd0 (87 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466dd0..0x00466e30 (TU 28, GAME).
 * - Semantics: Calls fn_4661f0 on global 0x5e96e8, clears 0x510570, then
 *   dispatches based on g_005e9dcc and g_005e9d84: if !g_005e9dcc -> fn_466890;
 *   else if !g_005e9d84 -> fn_466580; else -> fn_466890. In the g_005e9dcc case
 *   also calls fn_466a20. Finally calls fn_466bb0, fn_466c70 and tail-jumps to
 *   fn_466200 with same arg.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_4661f0(void *p);
extern void __fastcall fn_466200(void *p);
extern void __fastcall fn_466580(void);
extern void __fastcall fn_466890(void);
extern void __fastcall fn_466a20(void);
extern void __fastcall fn_466bb0(void);
extern void __fastcall fn_466c70(void);

extern unsigned char g_005e96e8[];
extern int g_005e9d84;
extern int g_005e9dcc;
extern int g_00510570;

void __fastcall t_466dd0(void)
{
    fn_4661f0(g_005e96e8);
    g_00510570 = 0;

    if (g_005e9dcc) {
        if (g_005e9d84 == 0) {
            fn_466580();
            fn_466a20();
        } else {
            fn_466890();
            fn_466a20();
        }
    } else {
        fn_466890();
    }

    fn_466bb0();
    fn_466c70();
    fn_466200(g_005e96e8);
}
