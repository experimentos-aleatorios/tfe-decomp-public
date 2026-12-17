/*
 * probes/r_4066d0/cand.c -- Clean C reconstruction of 0x004066d0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004066d0 (TU 0, GAME).
 * - Semantics: Calls fn_459c70, then searches an int array (selected by
 *   g_004c63ac: g_00a6a320 if nonzero, else g_00a6a6a0) at indices 12..29
 *   for a value equal to the return value in EAX from fn_459c70. Returns 0
 *   if found, otherwise returns the last compared value (EAX unchanged).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_004c63ac;
extern int g_00a6a320[];
extern int g_00a6a6a0[];

extern int __fastcall fn_459c70(void);

int __fastcall t_4066d0(void)
{
    int v;
    int *p;
    int i;

    v = fn_459c70();
    p = g_00a6a6a0;
    if (g_004c63ac)
        p = g_00a6a320;

    i = 12;
    p += 12;
    for (; i < 30; i++, p++) {
        if (v == *p)
            return 0;
    }
    return v;
}
