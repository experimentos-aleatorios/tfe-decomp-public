/*
 * probes/r_46bf20/READABLE.c -- Clean C reconstruction of 0x0046bf20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046bf20..0x0046bf90 (109 B code / 112 B span)
 * - Semantics: Opens cdaudio device via MCI; on failure clears g_00a86740
 *   and returns 0. On success queries track info via fn_49db40, stores
 *   result in g_0079eedc, sets time format to milliseconds, sets
 *   g_00a86740 to 1 and returns 1.
 * - Globals: g_00a86130 (MCI callback hwnd), g_00a86740 (CD audio ready flag),
 *   g_0079eedc (track info), g_004aa264 (mciSendStringA IAT).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef DWORD MCIERROR;

typedef MCIERROR (__stdcall *MCISendStringA_t)(const char *lpszCommand, char *lpszReturnString, UINT cchReturn, void *hwndCallback);

extern MCISendStringA_t g_004aa264;
extern int __cdecl fn_49db40(char *buf);

extern void *g_00a86130;
extern int g_00a86740;
extern int g_0079eedc;

extern const char g_004b81e0[]; /* "open cdaudio wait" */
extern const char g_004b81b8[]; /* "set cdaudio time format milliseconds" */

int __fastcall t_46bf20(void)
{
    char buf[256];
    MCISendStringA_t mci;

    mci = g_004aa264;
    if (mci(g_004b81e0, buf, 256, g_00a86130)) {
        g_00a86740 = 0;
        return 0;
    }

    g_0079eedc = fn_49db40(buf);
    mci(g_004b81b8, 0, 0, 0);
    g_00a86740 = 1;
    return 1;
}
