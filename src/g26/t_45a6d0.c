/*
 * probes/r_45a6d0/READABLE.c -- Clean C reconstruction of 0x0045a6d0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a6d0 (236 B code / 240 B span, TU 26).
 * - Semantics: Reads graphics config section/keys ("5 Element", "HAL",
 *   "Animations", "VSync", "EnableHAL", "ZBuffer") via config helpers,
 *   sets global flags accordingly, finalizes config, returns 1.
 * - Globals: g_004b5fec (Animations disable flag), g_006aebe4 (VSync),
 *   g_004b5ff0 (EnableHAL), g_005ea378 (ZBuffer).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (240/240, differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int g_004b5fec;
extern int g_004b5ff0;
extern int g_005ea378;
extern int g_006aebe4;

extern const char g_004b6040[]; /* "HAL" */
extern const char g_004b6048[]; /* "Animations" */
extern const char g_004b6058[]; /* "VSync" */
extern const char g_004b6060[]; /* "EnableHAL" */
extern const char g_004b6070[]; /* "ZBuffer" */
extern const char g_004b60c0[]; /* "5 Element" */

extern void __fastcall fn_46f4d0(const char *section);
extern void __fastcall fn_46f560(void);
extern void __fastcall fn_46f5b0(const char *name);
extern void __fastcall fn_46f6b0(void);
extern int __fastcall fn_46f7e0(const char *key, char *outFlag, int *outVal);

typedef struct {
    int val;
    char flag;
    char pad[0x1f];
} CfgBuf;

int __fastcall t_45a6d0(void)
{
    CfgBuf buf;

    fn_46f4d0(g_004b60c0);
    fn_46f5b0(g_004b6040);

    if (fn_46f7e0(g_004b6048, &buf.flag, &buf.val) && buf.val && !buf.flag) {
        g_004b5fec = 0;
    }

    if (fn_46f7e0(g_004b6058, &buf.flag, &buf.val) && buf.val && buf.flag) {
        g_006aebe4 = 1;
    }

    if (fn_46f7e0(g_004b6060, &buf.flag, &buf.val) && buf.val) {
        g_004b5ff0 = (buf.flag != 0);
    }

    if (fn_46f7e0(g_004b6070, &buf.flag, &buf.val) && buf.val && buf.flag) {
        g_005ea378 = 1;
    }

    fn_46f6b0();
    fn_46f560();
    return 1;
}
