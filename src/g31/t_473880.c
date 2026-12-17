/*
 * PORT NOTES (PC.EXE @ 0x00473880, TU 31):
 * - Builds per-channel (R, G, B) sorted palette index tables (g_007a0f1c,
 *   g_007a101c, g_007a111c) via CRT qsort (fn_49eab0) with comparator fn_473a90
 *   and cursor g_007a1220, then records packed (end << 8) + start run ranges
 *   in g_007a0c1c, g_007a0d1c, g_007a0e1c (64 ints each, 6-bit VGA DAC values).
 * - Preserves the original while-loop guard ordering (checking pal[idx*3 + c]
 *   == val before i < 256) and memset(..., -1, 256) with intrinsic memset.
 */

#include <string.h>
#pragma intrinsic(memset)

extern int g_007a0c18;
extern int g_007a0c1c[64];
extern int g_007a0d1c[64];
extern int g_007a0e1c[64];
extern unsigned char g_007a0f1c[256];
extern unsigned char g_007a101c[256];
extern unsigned char g_007a111c[256];
extern unsigned char *g_007a121c;
extern unsigned char *g_007a1220;

extern int __cdecl fn_473a90(const void *a, const void *b);
extern void __cdecl fn_49eab0(void *base, unsigned int num, unsigned int width,
                             int (__cdecl *compare)(const void *, const void *));

void __fastcall t_473880(unsigned char *pal)
{
    int i;
    int start;
    int end;
    unsigned char val;

    if (!pal) {
        return;
    }

    g_007a121c = 0;
    g_007a0c18 = (int)pal;

    for (i = 0; i < 256; i++) {
        g_007a0f1c[i] = (unsigned char)i;
        g_007a101c[i] = (unsigned char)i;
        g_007a111c[i] = (unsigned char)i;
    }

    g_007a1220 = pal;
    fn_49eab0(g_007a0f1c, 256, 1, fn_473a90);
    g_007a1220++;
    fn_49eab0(g_007a101c, 256, 1, fn_473a90);
    g_007a1220++;
    fn_49eab0(g_007a111c, 256, 1, fn_473a90);

    memset(g_007a0c1c, -1, sizeof(g_007a0c1c));
    i = 0;
    do {
        start = i;
        end = i;
        i++;
        val = pal[g_007a0f1c[start] * 3];
        while (pal[g_007a0f1c[i] * 3] == val && i < 256) {
            end = i;
            i++;
        }
        g_007a0c1c[val] = (end << 8) + start;
    } while (i < 256);

    memset(g_007a0d1c, -1, sizeof(g_007a0d1c));
    i = 0;
    do {
        start = i;
        end = i;
        i++;
        val = pal[g_007a101c[start] * 3 + 1];
        while (pal[g_007a101c[i] * 3 + 1] == val && i < 256) {
            end = i;
            i++;
        }
        g_007a0d1c[val] = (end << 8) + start;
    } while (i < 256);

    memset(g_007a0e1c, -1, sizeof(g_007a0e1c));
    i = 0;
    do {
        start = i;
        end = i;
        i++;
        val = pal[g_007a111c[start] * 3 + 2];
        while (pal[g_007a111c[i] * 3 + 2] == val && i < 256) {
            end = i;
            i++;
        }
        g_007a0e1c[val] = (end << 8) + start;
    } while (i < 256);
}
