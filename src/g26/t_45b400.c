/*
 * probes/r_45b400/READABLE.c
 *
 * MATCHED: 0x0045b400..0x0045b650 (584 B code / 592 B span, TU g26)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 55/55 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Merged 0xCC mid-instruction false-split (`0x0045b400..0x0045b45d` + `0x0045b45d..0x0045b650`,
 *   where `push 0x4b68cc` had `0xcc` as its low immediate byte).
 * - Sections: `.text` only (switch jump table `0x0045b5fc..0x0045b623` + 36-byte index table
 *   `0x0045b624..0x0045b647` emitted in `.text`; no `.rdata`/`.data`/`.bss`).
 * - IAT: `0x004aa1a8` = `KERNEL32.dll!GetModuleFileNameA` via `__declspec(dllimport)`.
 * - Uses `#pragma intrinsic(memset, strlen, strcpy)`.
 * - Source order in `switch (g_00a866b0)` places `case 35:` between `case 31:` and `case 32:`,
 *   matching the jump-table layout byte-for-byte.
 */

#include <stddef.h>

void * __cdecl memset(void *dst, int val, size_t count);
size_t __cdecl strlen(const char *s);
char * __cdecl strcpy(char *dst, const char *src);
#pragma intrinsic(memset, strlen, strcpy)

__declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(
    void *hModule,
    char *lpFilename,
    unsigned long nSize
);

extern int __cdecl fn_49c8f0(char *dst, const char *fmt, ...);
extern void __fastcall fn_4717a0(void);
extern void __fastcall fn_45bc90(char *path);

extern unsigned char g_00a86858[0x2a80];
extern unsigned char g_00a865b0[0x110];
extern int g_00a866b0;
extern int g_00a866b4;
extern char g_00a864b0[];
extern void *g_00a86128;
extern char g_00a86756[];

extern const char g_004b68cc[];
extern const char g_004b68d8[];
extern const char g_004b68c4[];
extern const char g_004b68bc[];
extern const char g_004b68b0[];
extern const char g_004b68a4[];
extern const char g_004b6898[];
extern const char g_004b688c[];
extern const char g_004b687c[];
extern const char g_004b686c[];

void __fastcall t_45b400(void)
{
    char buf[256];
    char path[256];
    int i;

    memset(g_00a86858, 0, sizeof(g_00a86858));
    memset(g_00a865b0, 0, sizeof(g_00a865b0));
    fn_4717a0();

    switch (g_00a866b0) {
    case 1:
        fn_49c8f0(buf, g_004b68cc, g_004b68d8, g_00a866b4, '>', g_00a864b0);
        break;
    case 10:
        fn_49c8f0(buf, g_004b68cc, g_004b68c4, g_00a866b4, '>', g_00a864b0);
        break;
    case 20:
        fn_49c8f0(buf, g_004b68cc, g_004b68bc, g_00a866b4, '>', g_00a864b0);
        break;
    case 31:
        fn_49c8f0(buf, g_004b68cc, g_004b68b0, g_00a866b4, '>', g_00a864b0);
        break;
    case 35:
        fn_49c8f0(buf, g_004b68cc, g_004b68a4, g_00a866b4, '>', g_00a864b0);
        break;
    case 32:
        fn_49c8f0(buf, g_004b68cc, g_004b6898, g_00a866b4, '>', g_00a864b0);
        break;
    case 33:
        fn_49c8f0(buf, g_004b68cc, g_004b688c, g_00a866b4, '>', g_00a864b0);
        break;
    case 34:
        fn_49c8f0(buf, g_004b68cc, g_004b687c, g_00a866b4, '>', g_00a864b0);
        break;
    case 36:
        fn_49c8f0(buf, g_004b68cc, g_004b686c, g_00a866b4, '>', g_00a864b0);
        break;
    }

    if (buf[strlen(buf)] == '>') {
        buf[strlen(buf)] = '\0';
    }

    GetModuleFileNameA(g_00a86128, path, 0x100);
    for (i = (int)strlen(path); i >= 0; i--) {
        if (path[i] == '\\') {
            break;
        }
    }
    path[i] = '\0';
    fn_45bc90(path);
    strcpy(g_00a86756, path);
}
