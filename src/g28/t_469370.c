/*
 * probes/r_469370/cand.c -- Clean C reconstruction of 0x00469370
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469370..0x00469480 (TU 28, GAME).
 * - __fastcall two-register entry with one stack argument; returns 0 in eax.
 * - Stack path copies a 256-byte string and two side values into a 264-byte
 *   slot array; the null-string path flushes those slots back through the
 *   font drawing helper and resets the stack depth.
 * - MSVC 5.0 SP3 idiom: indirect helper calls keep each global-depth read as
 *   a fresh load, matching the reloads around the target's strncpy/store
 *   sequence while retaining the original CFG and callee-saved allocation.
 */

#include <string.h>

extern int g_006aebe8;
extern int g_006aebf0;
extern int g_00a8646c;
extern int g_006aebe0;

extern char g_004b7e08[];

typedef struct R469370Entry {
    char str[256];
    int f1;
    int f2;
} R469370Entry;

extern R469370Entry g_0069e3e0[];

typedef struct GlyphFont {
    char pad0[0x08];
    int width;
    char pad0c[0x0c];
    unsigned int base;
    unsigned int count;
    unsigned char *advance;
} GlyphFont;

extern void __fastcall fn_45c4d0(GlyphFont *font, int color, char *text, int x, int a5, int a6);
extern int __cdecl fn_45b2b0(int a1, int a2, ...);

int __fastcall t_469370(char *str, int a2, int a3)
{
    if (str != 0) {
        if (g_006aebf0 == 0) {
            fn_45c4d0((GlyphFont *)g_00a8646c, g_006aebe8, str, a2, a3, 1);
            return 0;
        }

        if (g_006aebe0 >= 0xff) {
            fn_45b2b0(0, (int)g_004b7e08);
            return 0;
        }

        strncpy(g_0069e3e0[g_006aebe0].str, str, 0x100);
        {
            R469370Entry *p = g_0069e3e0 + g_006aebe0;
            p->f1 = a2;
        }
        {
            R469370Entry *p = g_0069e3e0 + g_006aebe0;
            p->f2 = a3;
        }
        g_006aebe0 = g_006aebe0 + 1;

        return 0;
    }

    {
        R469370Entry *entry = g_0069e3e0;
        int i = 0;

        if (g_006aebe0 > 0) {
            do {
                fn_45c4d0((GlyphFont *)g_00a8646c, g_006aebe8,
                          entry->str, entry->f1, entry->f2, 0);
                i++;
                entry++;
            } while (i < g_006aebe0);
        }

        g_006aebe0 = 0;
        return 0;
    }
}
