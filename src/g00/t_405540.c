/*
 * probes/r_405540/READABLE.c -- Clean C reconstruction of 0x00405540 (160 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405540..0x004055df (TU 0, GAME region, one direct caller).
 * - Semantics: Selects a localized MENU text file based on the language byte at
 *   offset 0x61 of global 0x004b5c58 (0=FRA, 1=ENG, 2=RFA, 3=ITA, 4=SPA,
 *   default=ENG), opens it via fn_402840 into g_004c631c, then if successful
 *   initializes 16 name entries (stride 0x20) at g_00a6a780 by formatting
 *   "NAME_MISS_%d" (1..16), looking up each string in the menu file via
 *   fn_42e3b0, and copying it to the destination via fn_42df10 with flag 0.
 *   fn_42ded0 performs any prerequisite setup.
 * - Globals: g_004b5c58 (language struct pointer), g_004c631c (menu file handle),
 *   g_00a6a780..g_00a6a980 (name table), and extern string literals g_004ad458
 *   ("NAME_MISS_%d") plus g_004ad468/47c/490/4a4/4b8 (menu filenames).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern unsigned char *g_004b5c58;
extern void *g_004c631c;
extern char g_00a6a780[];
extern char g_00a6a980[];

extern const char g_004ad458[];
extern const char g_004ad468[];
extern const char g_004ad47c[];
extern const char g_004ad490[];
extern const char g_004ad4a4[];
extern const char g_004ad4b8[];

extern void *__fastcall fn_402840(const char *name);
extern void __fastcall fn_42ded0(void);
extern void __fastcall fn_42e3b0(char *name, void *file, char *out);
extern void __fastcall fn_42df10(char *out, char *dst, int flag);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, int n);

void __fastcall t_405540(void)
{
    unsigned char lang;
    const char *namefile;
    char buf[64];
    char name[32];
    char *dst;
    int i;

    lang = g_004b5c58[0x61];

    if (lang == 0) {
        namefile = g_004ad4b8;
    } else if (lang == 1) {
        namefile = g_004ad468;
    } else if (lang == 2) {
        namefile = g_004ad4a4;
    } else if (lang == 3) {
        namefile = g_004ad490;
    } else if (lang == 4) {
        namefile = g_004ad47c;
    } else {
        namefile = g_004ad468;
    }

    g_004c631c = fn_402840(namefile);
    if (g_004c631c == 0) {
        return;
    }

    fn_42ded0();

    i = 0;
    dst = g_00a6a780;
    do {
        i++;
        fn_49c8f0(name, g_004ad458, i);
        fn_42e3b0(name, g_004c631c, buf);
        fn_42df10(buf, dst, 0);
        dst += 0x20;
    } while ((int)dst < (int)g_00a6a980);
}
