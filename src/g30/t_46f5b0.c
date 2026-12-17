#include <string.h>

#pragma intrinsic(memcpy, strcpy, strcat)

/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f5b0..0x0046f6b0 (253 B code / 256 B span)
 * - Semantics: If registry not open (g_007a0558 == 0), reports error via
 *   fn_45b2b0 and returns 0. Otherwise flushes and closes the current key
 *   (g_007a0550). On close failure sets g_007a0558=0 and returns 0. On
 *   success, counts backslash-separated path components, appends g_004ae600
 *   and path onto g_007a0350 via inline strcat, reopens the key under
 *   HKEY_LOCAL_MACHINE (0x80000002), updates g_007a0554 by component count,
 *   sets g_007a0558=1, and returns 1 if RegCreateKeyA succeeded.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern const char g_004ae600[2];
extern const char g_004b8b44[];
extern char g_007a0350[];
extern unsigned long g_007a0550;
extern int g_007a0554;
extern int g_007a0558;

extern int __cdecl fn_45b2b0(int, const char *);

extern long (__stdcall *g_004aa008)(unsigned long); /* RegFlushKey */
extern long (__stdcall *g_004aa00c)(unsigned long, const char *, unsigned long *); /* RegCreateKeyA */
extern long (__stdcall *g_004aa014)(unsigned long); /* RegCloseKey */

int __fastcall t_46f5b0(const char *path)
{
    char c;
    int components;
    const char *p;
    long rc;

    if (g_007a0558 == 0) {
        fn_45b2b0(0, g_004b8b44);
        return 0;
    }

    g_004aa008(g_007a0550);
    rc = g_004aa014(g_007a0550);
    g_007a0558 = 0;
    if (rc != 0) {
        return 0;
    }

    c = *path;
    components = 1;
    if (c != '\0') {
        p = path;
        while (*p != '\0') {
            if (*p == '\\') {
                components++;
            }
            p++;
        }
    }

    strcat(g_007a0350, g_004ae600);
    strcat(g_007a0350, path);

    rc = g_004aa00c(0x80000002UL, g_007a0350, &g_007a0550);
    g_007a0554 += components;
    g_007a0558 = 1;
    return rc == 0;
}