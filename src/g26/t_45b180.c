/*
 * probes/r_45b180/cand.c -- Clean C reconstruction of 0x0045b180 (58 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b180..0x0045b1c0 (TU 26, GAME).
 * - Semantics: If fastfile flag g_00546af8 is set and fn_470ec0(ctx) is nonzero,
 *   reports "Cannot write in fastfile" via fn_45b2b0(0, msg). Then forwards
 *   (ctx, param, arg) to fn_471340.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00546af8;
extern char g_004b6214[];

extern int __fastcall fn_470ec0(unsigned int arg);
extern void __cdecl fn_45b2b0(int a, const char *msg);
extern unsigned int __fastcall fn_471340(void *dst, void *src, unsigned int count);

void __fastcall t_45b180(void *ctx, int param, int arg)
{
    if (g_00546af8 && fn_470ec0((unsigned int)ctx)) {
        fn_45b2b0(0, g_004b6214);
    }
    fn_471340(ctx, (void *)param, (unsigned int)arg);
}