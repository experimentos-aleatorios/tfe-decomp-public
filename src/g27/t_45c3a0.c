/*
 * probes/r_45c3a0/READABLE.c -- Clean C reconstruction of 0x0045c3a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c3a0 (TU 27, 217 B code / 224 B span)
 * - Semantics: Shutdown/cleanup routine. Calls subsystem teardown helpers,
 *   releases g_00546b2c via fn_45d840 if set, then reports leaked resource
 *   counts (NbBmap/NbAlloc/NbPal) via sprintf + fn_45b3c0 unless
 *   g_00a866d4 == 1 or g_00a866dc is set. Returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B span, 0 differing bytes, lawcheck CLEAN, PLANT OK.
 */

extern int g_00546b2c;
extern int g_00a866d4;
extern int g_00a866dc;
extern int g_00a86724;
extern int g_00a86728;
extern int g_00a8672c;

extern const char g_004b6938[]; /* "LSI_Var.NbPal: %d" */
extern const char g_004b694c[]; /* "LSI_Var.NbAlloc: %d" */
extern const char g_004b6960[]; /* "LSI_Var.NbBmap: %d" */

extern void __fastcall fn_458300(void);
extern void __cdecl fn_45b3c0(const char *buf);
extern void __fastcall fn_45c8e0(void);
extern void __fastcall fn_45d840(int p);
extern void __fastcall fn_45ea50(void);
extern void __fastcall fn_46b270(void);
extern void __fastcall fn_46c200(void);
extern void __fastcall fn_46c5f0(void);
extern void __fastcall fn_471ec0(void);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

int __fastcall t_45c3a0(void)
{
    char buf[32];

    fn_46c200();
    fn_46b270();
    fn_471ec0();

    if (g_00546b2c != 0) {
        fn_45d840(g_00546b2c);
        g_00546b2c = 0;
    }

    fn_45c8e0();
    fn_46c5f0();
    fn_45ea50();
    fn_458300();

    if (g_00a866d4 != 1 && g_00a866dc == 0) {
        if (g_00a86728 != 0) {
            fn_49c8f0(buf, g_004b6960, g_00a86728);
            fn_45b3c0(buf);
        }
        if (g_00a86724 != 0) {
            fn_49c8f0(buf, g_004b694c, g_00a86724);
            fn_45b3c0(buf);
        }
        if (g_00a8672c != 0) {
            fn_49c8f0(buf, g_004b6938, g_00a8672c);
            fn_45b3c0(buf);
        }
    }

    return 1;
}
