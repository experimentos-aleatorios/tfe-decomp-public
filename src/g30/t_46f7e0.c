/*
 * probes/r_46f7e0/cand.c -- Clean C reconstruction of 0x0046f7e0 (103 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f7e0 (TU 30, GAME region).
 * - Semantics: Reads a registry value via RegQueryValueExA. If the registry
 *   key is not open (g_007a0558 == 0), prints an error via fn_45b2b0 and
 *   returns 0. Otherwise queries type/size then reads data into buf; returns
 *   1 on ERROR_SUCCESS, 0 on failure.
 * - Signature: int __fastcall t_46f7e0(const char *name, void *buf, unsigned long *size)
 *   (ret $0x4 = 1 stack arg, ecx=name, edx=buf).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned long DWORD;
typedef long LONG;
typedef void *HKEY;
typedef const char *LPCSTR;
typedef unsigned char *LPBYTE;
typedef DWORD *LPDWORD;

__declspec(dllimport) LONG __stdcall RegQueryValueExA(
    HKEY hKey, LPCSTR lpValueName, LPDWORD lpReserved,
    LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData);

extern const char g_004b8b44[];
extern unsigned long g_007a0550;
extern int g_007a0558;

extern int __cdecl fn_45b2b0(const char *a1, int a2);

int __fastcall t_46f7e0(const char *name, void *buf, unsigned long *size)
{
    if (g_007a0558 == 0) {
        fn_45b2b0(0, (int)g_004b8b44);
        return 0;
    }
    else {
        DWORD type;
        int ret;
        RegQueryValueExA((HKEY)g_007a0550, name, 0, &type, 0, size);
        ret = RegQueryValueExA((HKEY)g_007a0550, name, 0, &type, (LPBYTE)buf, size);
        ret = (ret == 0);
        return ret;
    }
}
