/*
 * src/g45/t_47b5c0.c -- Clean C reconstruction of 0x0047b5c0 (686 B code / 688 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047b5c0..0x0047b870 (TU 45, GAME).
 * - Semantics: Dynamically loads Glide/SGL DLL exports via LoadLibraryA / GetProcAddress.
 * - Verification: 688/688 B (686 B code), 0 differing bytes, 87 relocs exact, lawcheck CLEAN, PLANT OK.
 */

#include <windows.h>

extern void *g_7bce54;

extern void __cdecl fn_45b2b0(int a, const char *msg);
extern void __cdecl fn_45b3c0(const char *msg);

extern const char g_004c0188[];
extern const char g_004c00cc[];
extern const char g_004c00b4[];
extern const char g_004c0094[];
extern const char g_004c0078[];
extern const char g_004c0054[];
extern const char g_004c0040[];
extern const char g_004c0024[];
extern const char g_004c0014[];
extern const char g_004bfffc[];
extern const char g_004bffe8[];
extern const char g_004bffcc[];
extern const char g_004bffbc[];
extern const char g_004bffa4[];
extern const char g_004bff90[];
extern const char g_004bff74[];
extern const char g_004bff60[];
extern const char g_004bff44[];
extern const char g_004bff30[];
extern const char g_004bff14[];
extern const char g_004bff00[];
extern const char g_004bfee4[];
extern const char g_004bfed4[];
extern const char g_004bfebc[];
extern const char g_004bfea4[];
extern const char g_004bfe84[];
extern const char g_004bfe74[];
extern const char g_004bfe5c[];
extern const char g_004bfe48[];
extern const char g_004bfe2c[];
extern const char g_004bfe10[];
extern const char g_004bfdec[];

extern void *g_a7b414;
extern void *g_a7b3e4;
extern void *g_a7b404;
extern void *g_a7b3ec;
extern void *g_a7b3fc;
extern void *g_a7b3f8;
extern void *g_a7b3f0;
extern void *g_a7b408;
extern void *g_a7b3e0;
extern void *g_a7b3dc;
extern void *g_a7b3f4;
extern void *g_a7b40c;
extern void *g_a7b400;
extern void *g_a7b3e8;
extern void *g_a7b410;

int __cdecl t_47b5c0(void)
{
    g_7bce54 = LoadLibraryA(g_004c0188);
    if (!g_7bce54) {
        if (GetLastError() != 0x485) {
            fn_45b2b0(0, g_004c00cc);
        }
        return 0;
    }

    g_a7b414 = GetProcAddress(g_7bce54, g_004c00b4);
    if (!g_a7b414) {
        fn_45b3c0(g_004c0094);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3e4 = GetProcAddress(g_7bce54, g_004c0078);
    if (!g_a7b3e4) {
        fn_45b3c0(g_004c0054);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b404 = GetProcAddress(g_7bce54, g_004c0040);
    if (!g_a7b404) {
        fn_45b3c0(g_004c0024);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3ec = GetProcAddress(g_7bce54, g_004c0014);
    if (!g_a7b3ec) {
        fn_45b3c0(g_004bfffc);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3fc = GetProcAddress(g_7bce54, g_004bffe8);
    if (!g_a7b3fc) {
        fn_45b3c0(g_004bffcc);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3f8 = GetProcAddress(g_7bce54, g_004bffbc);
    if (!g_a7b3f8) {
        fn_45b3c0(g_004bffa4);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3f0 = GetProcAddress(g_7bce54, g_004bff90);
    if (!g_a7b3f0) {
        fn_45b3c0(g_004bff74);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b408 = GetProcAddress(g_7bce54, g_004bff60);
    if (!g_a7b408) {
        fn_45b3c0(g_004bff44);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3e0 = GetProcAddress(g_7bce54, g_004bff30);
    if (!g_a7b3e0) {
        fn_45b3c0(g_004bff14);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3dc = GetProcAddress(g_7bce54, g_004bff00);
    if (!g_a7b3dc) {
        fn_45b3c0(g_004bfee4);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3f4 = GetProcAddress(g_7bce54, g_004bfed4);
    if (!g_a7b3f4) {
        fn_45b3c0(g_004bfebc);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b40c = GetProcAddress(g_7bce54, g_004bfea4);
    if (!g_a7b40c) {
        fn_45b3c0(g_004bfe84);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b400 = GetProcAddress(g_7bce54, g_004bfe74);
    if (!g_a7b400) {
        fn_45b3c0(g_004bfe5c);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b3e8 = GetProcAddress(g_7bce54, g_004bfe48);
    if (!g_a7b3e8) {
        fn_45b3c0(g_004bfe2c);
        FreeLibrary(g_7bce54);
        return 0;
    }
    g_a7b410 = GetProcAddress(g_7bce54, g_004bfe10);
    if (!g_a7b410) {
        fn_45b3c0(g_004bfdec);
        FreeLibrary(g_7bce54);
        return 0;
    }
    return 1;
}
