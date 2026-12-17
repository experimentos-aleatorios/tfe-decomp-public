/*
 * probes/r_46b440/READABLE.c -- Clean C reconstruction of 0x0046b440
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b440..0x0046b49c (92 B code / 96 B span).
 * - Semantics: If sound system is initialized (g_00a8673c), conditionally logs
 *   "StopSound" via fn_45b2b0 when debug flag g_00a89300 is set; otherwise
 *   proceeds with ok=1. If ok is non-zero and the object pointer (ecx/esi)
 *   is non-null and fn_46b4a0(obj) == 1, calls fn_46beb0(obj, 0) and
 *   fn_46bda0(obj, arg).
 * - Globals: g_00a8673c (sound init flag), g_00a89300 (debug/log flag).
 * - Strings: g_004b7f48 "StopSound", g_004b7eb4 (log category/format).
 * - Callees: fn_45b2b0 (cdecl, returns int), fn_46b4a0, fn_46beb0, fn_46bda0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (96/96 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern int g_00a8673c;
extern int g_00a89300;
extern const char g_004b7f48[];
extern const char g_004b7eb4[];

extern int __cdecl fn_45b2b0(int level, const char *fmt, const char *msg);
extern int __fastcall fn_46b4a0(void *obj);
extern void __fastcall fn_46beb0(void *obj, int arg);
extern void __fastcall fn_46bda0(void *obj, void *arg);

void __fastcall t_46b440(void *ecx, void *edx)
{
    void *esi;
    void *edi;
    int ok;

    esi = ecx;
    edi = edx;

    if (g_00a8673c == 0)
        return;

    if (g_00a89300 != 0) {
        ok = fn_45b2b0(8, g_004b7eb4, g_004b7f48);
    } else {
        ok = 1;
    }

    if (ok == 0)
        return;
    if (esi == 0)
        return;

    if (fn_46b4a0(esi) == 1) {
        fn_46beb0(esi, 0);
        fn_46bda0(esi, edi);
    }
}
