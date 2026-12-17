/*
 * probes/r_46f6b0/cand.c -- Clean C reconstruction of 0x0046f6b0 (200 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f6b0 (TU 30, GAME).
 * - Semantics: Closes current registry key and moves up one level in the path.
 *   Checks opened flag (g_007a0558) and depth (g_007a0554); on error reports via
 *   fn_45b2b0. Flushes/closes current HKEY (g_007a0550), truncates path buffer
 *   (g_007a0350) at last '\\', reopens parent via RegCreateKeyA(HKEY_LOCAL_MACHINE).
 * - Returns 1 on success, 0 on failure.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>

typedef long LONG;
typedef void *HKEY;
typedef const char *LPCSTR;
typedef HKEY *PHKEY;

#define HKEY_LOCAL_MACHINE ((HKEY)0x80000002)

extern int g_007a0558;
extern int g_007a0554;
extern HKEY g_007a0550;
extern char g_007a0350[];

extern void __cdecl fn_45b2b0(int a, const char *msg);

extern LONG (__stdcall *g_004aa008)(HKEY hKey);                                  /* RegFlushKey */
extern LONG (__stdcall *g_004aa00c)(HKEY hKey, LPCSTR lpSubKey, PHKEY phkResult); /* RegCreateKeyA */
extern LONG (__stdcall *g_004aa014)(HKEY hKey);                                  /* RegCloseKey */

extern const char g_004b8b44[];
extern const char g_004b8b68[];

int __fastcall t_46f6b0(void)
{
    int i;
    LONG r;

    if (g_007a0558 == 0) {
        fn_45b2b0(0, g_004b8b44);
        return 0;
    }
    if (g_007a0554 == 0) {
        fn_45b2b0(0, g_004b8b68);
        return 0;
    }

    g_004aa008(g_007a0550);
    if (g_004aa014(g_007a0550) != 0) {
        g_007a0558 = 0;
        return 0;
    }
    g_007a0558 = 0;

    i = (int)strlen(g_007a0350) - 1;
    if (g_007a0350[i] != '\\') {
        do {
            i--;
        } while (g_007a0350[i] != '\\');
    }
    g_007a0350[i] = '\0';

    r = g_004aa00c(HKEY_LOCAL_MACHINE, g_007a0350, &g_007a0550);
    g_007a0558 = 1;
    g_007a0554 = g_007a0554 - 1;
    return (r == 0) ? 1 : 0;
}
