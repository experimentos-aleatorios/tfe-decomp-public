/*
 * probes/r_459ea0/READABLE.c -- Clean C reconstruction of 0x00459ea0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459ea0..0x00459eb2 (18 B code, 32 B span incl. padding).
 * - Semantics: caches the incoming argument in g_00545958, then invokes the
 *   0x004643e0 handler with &g_005ea388 as its register argument and the
 *   original value wrapped as its stack-passed argument.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (32/32 B, 0 differing bytes), lawcheck CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct HandlerArg {
    void *value;
} HandlerArg;

extern void *g_00545958;
extern char g_005ea388;
extern void __fastcall fn_4643e0(void *context, HandlerArg arg);

void __fastcall t_459ea0(void *arg)
{
    HandlerArg boxed;
    boxed.value = arg;
    g_00545958 = arg;
    fn_4643e0(&g_005ea388, boxed);
}
