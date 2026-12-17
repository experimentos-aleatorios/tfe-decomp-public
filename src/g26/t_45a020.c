/*
 * probes/r_45a020/READABLE.c -- Clean C reconstruction of 0x0045a020
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045a020..0x0045a0b0 (138 B code / 144 B span, TU 26).
 * - Semantics: Reads global index g_004b5fa0; if -1 returns 0. Formats a filename
 *   into a 256-byte stack buffer as "%s.%d" ("default", index). Returns 0 if dst
 *   is NULL or size <= 0. Otherwise opens via fn_45af50(buf, 0x8302), reads via
 *   fn_45b180(ctx, dst, size), closes via fn_45b0e0(ctx), and returns bytes read.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 138 B code, 0 differing bytes, lawcheck CLEAN,
 *   verify --plant PLANT OK.
 */

extern int g_004b5fa0;
extern const char g_004b5ea0[]; /* "default" */
extern const char g_004b5fa4[]; /* "%s.%d" */

extern void *__fastcall fn_45af50(void *ctx, int mode);
extern int __fastcall fn_45b180(void *ctx, void *dst, int size);
extern void __fastcall fn_45b0e0(void *ctx);
extern int fn_49c8f0(char *dst, const char *fmt, ...);

int __fastcall t_45a020(void *dst, int size)
{
    char buf[256];
    int idx;
    void *ctx;
    int nread;

    idx = g_004b5fa0;
    if (idx == -1)
        return 0;

    fn_49c8f0(buf, g_004b5fa4, g_004b5ea0, idx);

    if (dst == 0)
        return 0;
    if (size <= 0)
        return 0;

    ctx = fn_45af50(buf, 0x8302);
    nread = fn_45b180(ctx, dst, size);
    fn_45b0e0(ctx);
    return nread;
}
