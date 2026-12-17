/*
 * probes/r_46d220/READABLE.c -- Clean C reconstruction of 0x0046d220 (A+)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046d220..0x0046d2a2 (130 B code / 144 B span incl. padding).
 * - Semantics: varargs formatter wrapper. Formats into a 256-byte stack buffer `cmd`
 *   via fn_49cfc0 (vsprintf-like), clears a 256-byte return buffer `ret`, logs the
 *   formatted command via fn_46d2b0, then issues an MCI command via mciSendStringA
 *   using `g_007a0228` as the command/alias prefix and `g_00a86130` as callback context.
 *   If mciSendStringA returns non-zero, returns 0; otherwise logs "returning %s"
 *   with `ret` and returns 1.
 * - Callees: fn_46d2b0 (cdecl), fn_49cfc0 (cdecl)
 * - IAT: mciSendStringA (WINMM.dll) via g_004aa264
 * - Data/Symbols: g_004b88e0 ("returning %s"), g_007a0228, g_00a86130
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned int MCIERROR;

extern MCIERROR (__stdcall *g_004aa264)(const char *lpszCommand, char *lpszReturnString, unsigned int cchReturn, void *hwndCallback);
extern const char g_004b88e0[];
extern char g_007a0228[];
extern void *g_00a86130;

extern int __cdecl fn_49cfc0(char *buf, const char *fmt, ...);
extern void __cdecl fn_46d2b0(const char *fmt, ...);

int __cdecl t_46d220(const char *fmt, ...)
{
    char cmd[256];
    char ret[256];

    /* Format the command string into cmd using caller varargs. */
    fn_49cfc0(cmd, fmt, (&fmt) + 1);

    /* Clear return buffer and log the raw command. */
    ret[0] = '\0';
    fn_46d2b0(cmd);

    /* Send MCI command; if it fails, return 0. */
    if (g_004aa264(cmd, g_007a0228, 0x100u, g_00a86130) != 0)
        return 0;

    /* On success, log the returned string and return 1. */
    fn_46d2b0(g_004b88e0, ret);
    return 1;
}
