#include <stddef.h>

/*
 * probes/r_414bf0/cand.c -- Clean C reconstruction of 0x00414bf0 (336 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414bf0..0x00414d40 (TU 11, GAME).
 * - Semantics: inventory/item-slot use logic; updates a packed 16-bit status
 *   word (union of int read / short write), consumes a slot when applicable.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Actor {
    unsigned char pad0[0x28];
    unsigned int flags28;
} Actor;

typedef struct Inventory {
    unsigned char pad0[0x18];
    short slots[1];
} Inventory;

/* Packed 16-bit status word: the target reads it 32-bit and writes 16-bit. */
typedef union FlagWord {
    unsigned int i;
    short s;
} FlagWord;

extern Inventory *g_004b5c58;
extern short g_004c6558;
extern FlagWord g_00a68fc4;
extern short g_00a68fd8;
extern short g_00a68fda;
extern short g_00a68fde;
extern short g_00a68fe0;

int __fastcall t_414bf0(Actor *self, int item, unsigned int arg)
{
    short count;

    if ((arg & self->flags28) == 0 && item != 0 && g_004b5c58->slots[item] == 0) {
        g_00a68fda = (short)0xffa0;
        g_00a68fd8 = (short)item;
        g_00a68fc4.s = (short)((g_00a68fc4.i & 0xfeff) | 0x80);
        return 1;
    }

    if (item == 6 || item == 9 || item == 12 || item == 13 || item == 14 || item == 15 ||
        item == 2 || item == 3 || item == 4 || item == 5 ||
        (g_004c6558 == 4 && item == 17)) {
        g_00a68fe0 = 300;
        g_00a68fde = (short)item;
        g_00a68fc4.s = (short)((g_00a68fc4.i & ~0x2000) | 0x1000);
    } else {
        count = g_004b5c58->slots[item];
        if (count != 0) {
            g_004b5c58->slots[item] = (short)(count - 1);
            g_00a68fe0 = 300;
            g_00a68fde = (short)item;
        g_00a68fc4.s = (short)((g_00a68fc4.i & ~0x2000) | 0x1000);
        }
    }

    if (item == 12 || item == 13 || item == 14 || item == 15 ||
        item == 2 || item == 3 || item == 4 || item == 5) {
        if (g_004c6558 == 15) {
            count = g_004b5c58->slots[item];
            if (count != 0) {
                g_004b5c58->slots[item] = (short)(count - 1);
                g_00a68fe0 = 300;
                g_00a68fde = (short)item;
                g_00a68fc4.s = (short)((g_00a68fc4.i & ~0x2000) | 0x1000);
            }
        }
    }

    return 0;
}
