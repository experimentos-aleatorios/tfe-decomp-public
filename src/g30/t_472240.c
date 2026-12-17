/*
 * probes/r_472240/READABLE.c
 *
 * MATCHED: 0x00472240..0x004723f0 (424 B code / 432 B span, TU g30)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 34/34 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Merged 0xCC mid-instruction false-split (`0x00472240..0x00472320` + `0x00472320..0x004723f0`,
 *   where `push 0x4b99cc` had `0xcc` as its low immediate byte).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - IAT: `0x004aa054` = `KERNEL32.dll!GetProfileStringA` declared with `__declspec(dllimport)`
 *   so MSVC 5.0 hoists `mov edi, DWORD PTR ds:__imp__GetProfileStringA@20` once into `edi`.
 * - Uses `#pragma intrinsic(strcmp)` for the 4 inline `strcmp` expansions.
 */

int __cdecl strcmp(const char *s1, const char *s2);
#pragma intrinsic(strcmp)

__declspec(dllimport) unsigned long __stdcall GetProfileStringA(
    const char *lpAppName,
    const char *lpKeyName,
    const char *lpDefault,
    char *lpReturnedString,
    unsigned long nSize
);

extern const char g_004b6a48[]; /* "LIBSYS" */
extern const char g_004b8034[]; /* "FALSE" */
extern const char g_004b8044[]; /* "TRUE" */
extern const char g_004b99c4[];
extern const char g_004b99cc[];
extern const char g_004b99d4[];
extern const char g_004b99dc[]; /* "Master" */
extern char g_007a0b08[];

extern int g_00a866c8;
extern int g_00a866cc;
extern int g_00a866d4;
extern int g_00a86708;

extern int __fastcall fn_474bd0(void);

int __fastcall t_472240(void)
{
    GetProfileStringA(g_004b6a48, g_004b99dc, g_004b8044, g_007a0b08, 0x100);
    if (strcmp(g_007a0b08, g_004b8044) == 0) {
        g_00a866d4 = 1;
        g_00a866c8 = 0;
        g_00a866cc = 0;
    } else {
        g_00a866d4 = 0;
        GetProfileStringA(g_004b6a48, g_004b99d4, g_004b8034, g_007a0b08, 0x100);
        g_00a866c8 = (strcmp(g_007a0b08, g_004b8044) == 0);
        GetProfileStringA(g_004b6a48, g_004b99cc, g_004b8034, g_007a0b08, 0x100);
        g_00a866cc = (strcmp(g_007a0b08, g_004b8044) == 0);
    }

    GetProfileStringA(g_004b6a48, g_004b99c4, g_004b8044, g_007a0b08, 0x100);
    if (strcmp(g_007a0b08, g_004b8044) == 0) {
        g_00a86708 = fn_474bd0();
        return 1;
    }
    g_00a86708 = 0;
    return 1;
}
