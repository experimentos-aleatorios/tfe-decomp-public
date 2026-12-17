/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00413df0..0x00413f70 (TU 11, 374 B code / 384 B span, 24 relocs).
 * - Semantics: Counts active inventory slots across the selected category, updates HUD
 *   selection flags in g_00a68fc4, ticks the 1000ms MM:SS:HH game clock, and eases g_00a68fc8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stddef.h>

typedef struct PlayerInv {
    unsigned int flags;
    unsigned char pad04[0x14];
    short slots[28];
} PlayerInv;

extern PlayerInv     *g_004b5c58;
extern int            g_004c6538;
extern short          g_00a371d6;
extern unsigned short g_00a68fc0;
extern short          g_00a68fc2;
extern struct { short flags; short pad_02; } g_00a68fc4;
extern int            g_00a69000;
extern unsigned char  g_00a68fd4;
extern unsigned char  g_00a68fd5;
extern unsigned char  g_00a68fd6;
extern short          g_00a68fc8;
extern short          g_00a68fca;

void __fastcall t_413df0(void)
{
    PlayerInv *obj;
    short count;
    int last;
    short *p;
    int i;

    obj = g_004b5c58;
    count = 0;
    last = -1;

    if (g_00a371d6 == 2 || g_00a371d6 == 3) {
        for (i = 1, p = &obj->slots[1]; i <= 21; i++, p++) {
            if (*p != 0) {
                count++;
                last = i;
            }
        }
    } else {
        switch ((int)g_00a68fc2) {
        case 0:
            for (i = 2, p = &obj->slots[2]; i <= 20; i++, p++) {
                if (*p != 0) {
                    count++;
                    last = i;
                }
            }
            break;
        case 1:
            for (i = 25, p = &obj->slots[25]; i <= 27; i++, p++) {
                if (*p != 0) {
                    count++;
                    last = i;
                }
            }
            break;
        case 2:
            if (obj->slots[21] != 0) {
                count = 1;
                last = 21;
            }
            break;
        }
    }

    if (count != 0) {
        obj->slots[0] = 0;
        if (count == 1) {
            if (g_00a68fc0 == (unsigned short)last) {
                g_00a68fc4.flags = (short)(g_00a68fc4.flags & 0xFFFD);
            } else {
                g_00a68fc4.flags = (short)(g_00a68fc4.flags | 2);
            }
        }
    } else {
        if (g_00a68fc0 != 0 && g_00a68fc0 != (unsigned short)last) {
            g_00a68fc4.flags = (short)(g_00a68fc4.flags | 2);
            obj->slots[0] = 1;
        } else {
            g_00a68fc4.flags = (short)(g_00a68fc4.flags & 0xFFFD);
            obj->slots[0] = 0;
        }
    }

    if (g_004c6538 - g_00a69000 >= 1000) {
        if ((g_004b5c58->flags & 0x2010) == 0) {
            g_00a68fd5++;
            if (g_00a68fd5 == 0x3c) {
                g_00a68fd5 = 0;
                g_00a68fd4++;
                if (g_00a68fd4 == 0x3c) {
                    g_00a68fd4 = 0;
                    g_00a68fd6++;
                }
            }
            g_00a69000 += 1000;
        }
    }

    g_00a68fc8 = (short)(g_00a68fc8 + (short)(((int)g_00a68fca - (int)g_00a68fc8) / 4));
}
