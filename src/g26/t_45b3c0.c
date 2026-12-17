/*
 * probes/r_45b3c0/cand.c -- Clean C reconstruction of 0x0045b3c0 (64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b3c0 (TU 26, GAME).
 * - Semantics: if global flag g_00a866d4 is zero, formats a varargs message
 *   into a 256-byte stack buffer via fn_49cfc0 (vsprintf-like) and passes it
 *   to fn_471410(buffer, 0, 0). If flag is set, returns immediately.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a866d4;
extern void __cdecl fn_49cfc0(char *buf, const char *fmt, char *args);
extern void __fastcall fn_471410(const char *buf, int a, int b);

void __cdecl t_45b3c0(const char *fmt, ...)
{
    char buf[256];

    if (g_00a866d4 == 0) {
        char *args;

        args = (char *)&fmt + sizeof(fmt);
        fn_49cfc0(buf, fmt, args);
        fn_471410(buf, 0, 0);
    }
}
