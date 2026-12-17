/*
 * probes/r_46f4d0/READABLE.c -- Clean C reconstruction of 0x0046f4d0 (135 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046f4d0..0x0046f560 (TU 30, GAME).
 * - Semantics: Opens or creates a registry key under HKLM\SOFTWARE\Kalisto\<name>.
 *   If a key is already open (g_007a0558 != 0), logs an error via fn_45b2b0.
 *   Formats the subkey path with fn_49c8f0 (sprintf-like) into g_007a0350,
 *   tries RegOpenKeyExA (KEY_READ|KEY_WRITE|...), falls back to RegCreateKeyA on failure.
 *   Sets g_007a0558=1, g_007a0554=0, returns 1 on success (result==0), 0 on failure.
 * - Globals: g_007a0350 (char[] subkey buffer), g_007a0550 (HKEY),
 *   g_007a0554 (int), g_007a0558 (int opened flag).
 * - IAT: g_004aa00c = RegCreateKeyA, g_004aa010 = RegOpenKeyExA.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (144/144 B, 0 differing), lawcheck --strict-code CLEAN, plant OK.
 */

extern int g_007a0558;
extern int g_007a0554;
extern unsigned long g_007a0550;
extern char g_007a0350[];

extern const char g_004b8a10[]; /* "Kalisto" */
extern const char g_004b8b10[]; /* "SOFTWARE\\%s\\%s" */
extern const char g_004b8b20[]; /* "Error : Registery already opened..." */

extern void __cdecl fn_45b2b0(int a, const char *msg);
extern void __cdecl fn_49c8f0(char *buf, const char *fmt, const char *a, const char *b);

extern long (__stdcall *g_004aa00c)(unsigned long hKey, const char *lpSubKey, unsigned long *phkResult);
extern long (__stdcall *g_004aa010)(unsigned long hKey, const char *lpSubKey, unsigned long ulOptions, unsigned long samDesired, unsigned long *phkResult);

int __fastcall t_46f4d0(const char *name)
{
    long result;

    if (g_007a0558 != 0) {
        fn_45b2b0(0, g_004b8b20);
    }

    fn_49c8f0(g_007a0350, g_004b8b10, g_004b8a10, name);

    result = g_004aa010(0x80000002UL, g_007a0350, 0, 0x20019UL, &g_007a0550);
    if (result != 0) {
        result = g_004aa00c(0x80000002UL, g_007a0350, &g_007a0550);
    }

    g_007a0558 = 1;
    g_007a0554 = 0;
    return result == 0;
}
