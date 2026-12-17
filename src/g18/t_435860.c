/*
 * probes/r_435860/READABLE.c -- Clean C reconstruction of 0x00435860 (145 B code / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435860..0x00435900 (TU 18).
 * - Semantics: Shutdown/reset routine. Calls subsystem teardown/init
 *   functions in sequence. If g_004c63f0 is non-null, releases it via
 *   fn_42ddb0 and clears it. Passes fixed object pointers at 0x00a380c0
 *   and 0x00a4a058 to fn_43b040. After final teardown call, clears several
 *   globals; clears g_004c63e4 only when bit 3 is set in *g_004b5c58.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_45a240(void);
extern void __fastcall fn_4409f0(int arg);
extern void __fastcall fn_42ddb0(void *p);
extern void __fastcall fn_448fe0(void);
extern void __fastcall fn_43b040(void *p);
extern void __fastcall fn_43b080(void);
extern void __fastcall fn_450470(void);
extern void __fastcall fn_422d10(void);
extern void __fastcall fn_42e420(void);
extern void __fastcall fn_4441d0(void);
extern void __fastcall fn_458300(void);

extern void *g_004c63f0;
extern unsigned char g_004c63e0;
extern int g_004c64b8;
extern int g_004c63dc;
extern unsigned char *g_004b5c58;
extern int g_004c63e4;
extern int g_004c6548;
extern int g_004c6544;
extern int g_00a371c0;
extern unsigned char g_00a380c0[];
extern unsigned char g_00a4a058[];

void __fastcall t_435860(void)
{
    fn_45a240();
    fn_4409f0(0);

    if (g_004c63f0 != 0) {
        fn_42ddb0(g_004c63f0);
        g_004c63f0 = 0;
    }

    fn_448fe0();
    fn_43b040(g_00a380c0);
    fn_43b040(g_00a4a058);
    fn_43b080();
    fn_450470();
    fn_422d10();
    fn_42e420();
    fn_4441d0();
    fn_458300();

    g_004c63e0 = 0;
    g_004c64b8 = 0;
    g_004c63dc = 0;
    if (*g_004b5c58 & 8) {
        g_004c63e4 = 0;
    }
    g_004c6548 = 0;
    g_004c6544 = 0;
    g_00a371c0 = 0;
}
