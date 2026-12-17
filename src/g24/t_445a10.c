/* PORT NOTES:
 * r_445a10 -- PC.EXE VA 0x00445a10 (356 B / 368 B span)
 *
 * __fastcall(ecx=idx, edx=countPtr, stack: out, radius)
 * Collects deduplicated 16-bit IDs from a 2D grid lookup into out[],
 * capped at 200 entries. idx indexes g_00a2fa00 (stride 0x24) for
 * origin (fieldA negated as X, fieldC as Y). Scans grid cells in
 * [xMin..xMax] x [yMin..yMax] where bounds are (origin +/- radius +/- 1)/512.
 * For each cell, reads a word offset from (g_00a35f98+4) table at
 * index (x + yStart/8), then walks the 0xFFFF-terminated word list at
 * base+offset, inserting unseen values into out.
 * Globals: g_00a2fa00 (AnimInfo array), g_00a35f98 (ushort pointer / table base).
 */
#include <stddef.h>
typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;
extern AnimInfo *g_00a2fa00;
extern unsigned short *g_00a35f98;

void __fastcall t_445a10(int idx, int *countPtr, short *out, int radius)
{
    int count = *countPtr;
    unsigned char *base = (unsigned char *)g_00a35f98 + 4;
    int fx = -(int)g_00a2fa00[idx].fieldA;
    int fy = (int)g_00a2fa00[idx].fieldC;
    int xMax = (fx + radius + 1) / 512;
    int yMin = (fy - radius - 1) / 512;
    int yMax = (fy + radius + 1) / 512;
    int xMin = (fx - radius - 1) / 512;
    int x;

    for (x = xMin; x <= xMax; x++) {
        int y;
        if (yMin > yMax) continue;
        for (y = yMin; y <= yMax; y++) {
            int yStart = y * 512;
            unsigned short off = *(unsigned short *)(base + ((yStart / 8) + x) * 2);
            unsigned short *p = (unsigned short *)(base + off);
            unsigned int value = *p++;
            if (value != 0xFFFFu) {
                do {
                    int i;
                    for (i = 0; i < count; i++) {
                        if (out[i] == value) {
                            break;
                        }
                    }
                    if (i == count && count < 200) {
                        out[count] = (short)value;
                        count++;
                    }
                    value = *p++;
                } while (value != 0xFFFFu);
            }
        }
    }
    *countPtr = count;
}
