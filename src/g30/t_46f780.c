/*
 * probes/r_46f780/READABLE.c -- Clean C reconstruction of 0x0046f780
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f780 (TU 30, 94 B code / 96 B span).
 * - Semantics: Registry set wrapper. If registry key handle g_007a0558 is NULL,
 *   prints "Error : Registery isn't opened..." via fn_45b2b0 and returns 0.
 *   Otherwise maps type arg: 1 -> REG_SZ(1), 2 -> REG_MULTI_SZ(7), else returns 0.
 *   Calls RegSetValueExA(g_007a0550, name, 0, regType, data, cbData) and returns
 *   (result == ERROR_SUCCESS).
 * - Calling convention: __fastcall; ecx=name, edx=data, stack: [ret][cbData][type]
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (96/94/96, differing=0), verify --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

#include <windows.h>

extern HKEY g_007a0558;
extern HKEY g_007a0550;
extern const char g_004b8b44[];
extern void __cdecl fn_45b2b0(int a1, const char *msg);

int __fastcall t_46f780(const char *name, const void *data, DWORD cbData, DWORD type)
{
    DWORD regType;
    LONG result;

    if (g_007a0558 == 0) {
        fn_45b2b0(0, g_004b8b44);
        return 0;
    }

    switch (type) {
    case 1:
        regType = 1;
        break;
    case 2:
        regType = 7;
        break;
    default:
        return 0;
    }

    result = RegSetValueExA(g_007a0550, name, 0, regType, (const BYTE *)data, cbData);
    return result == 0;
}
