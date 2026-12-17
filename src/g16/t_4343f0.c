/*
 * probes/r_4343f0/READABLE.c
 *
 * MATCHED: 0x004343f0..0x00434830 (1,087 B code / 1,088 B span, TU g16)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 83/83 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Merged 0xCC mid-instruction false-split (`0x004343f0..0x0043442c` + `0x0043442c..0x00434830`,
 *   where `mov DWORD PTR ds:0x4c63cc, 0` had `0xcc` as its low address byte).
 * - Sections: `.text` only (inline 14-entry switch jump table `0x004347d8..0x0043480f` +
 *   31-byte index table `0x00434810..0x0043482e`; no `.rdata`/`.data`/`.bss`).
 * - Key breakthroughs:
 *   1. Declaring `g_00a68fc4` as a struct `{ short flags; short pad_02; }` (`sizeof >= 4`) makes
 *      MSVC 5.0 emit 5-byte 32-bit loads (`mov eax, ds:0xa68fc4`) + 8-bit `and`/`or` + 16-bit
 *      stores (`mov ds:0xa68fc4, ax`) at all 4 HUD-flag sites, locking the exact 1,088 B span.
 *   2. Writing `!(flags_00 & 0x02000000) && !(flags_00 & 0x00800000)` locked `eax`/`ecx` in the
 *      `item == 30` branch (`d=697 -> 6`).
 *   3. Grouping `[3,4]`, `[7,8,9]`, `[15]` as three separate cases with identical bodies emitted
 *      the exact 3 tail-merged jump-table entries `jt[0..2] -> 0x4346da`.
 *   4. Including `<windows.h>` flipped the remaining 6 SIB bytes (`[eax+ecx*1]` -> `[ecx+eax*1]`)
 *      in `case 25/26` and `default` (`d=6 -> 0`).
 */

#include <windows.h>

typedef struct SaveState4343f0 {
    unsigned int flags_00;
    unsigned short pad_04;
    unsigned char b_06;
    unsigned char pad_07[0x0d];
    unsigned char b_14;
    unsigned char pad_15[3];
    short inv[36]; /* +0x18 */
} SaveState4343f0;

typedef struct Player4343f0 {
    unsigned char pad_00[0x14];
    int f14;
    unsigned char pad_18[0x298 - 0x18];
    unsigned int f298;
    unsigned char pad_29c[0x2c2 - 0x29c];
    short w2c2;
    unsigned char pad_2c4[0x2f2 - 0x2c4];
    unsigned char b2f2;
    unsigned char b2f3;
    unsigned char pad_2f4[0x30a - 0x2f4];
    unsigned char b30a;
    unsigned char b30b;
} Player4343f0;

typedef struct Table16 {
    short val;
    unsigned char pad[14];
} Table16;

typedef struct HudState4343f0 {
    short flags;
    short pad_02;
} HudState4343f0;

extern SaveState4343f0 *g_004b5c58;
extern int g_004c63cc;
extern int g_004c6538;
extern short g_004c6558;
extern Player4343f0 *g_004c6560;
extern Table16 g_00a362d4[];
extern unsigned char g_00a366db;
extern short g_00a68fc2;
extern HudState4343f0 g_00a68fc4;
extern short g_00a68fcc;
extern short g_00a68fde;
extern short g_00a68fe0;
extern short g_00a68fe4;
extern short g_00a68fe6;
extern unsigned char g_00a6900a;
extern unsigned char g_00a6900b;
extern int g_00a6900c;

extern void __fastcall fn_424b60(int a, int b, int c, int d);
extern void __fastcall fn_434c90(Player4343f0 *p);

void __fastcall t_4343f0(int item)
{
    if (item == 30) {
        if (!(g_004b5c58->flags_00 & 0x02000000) && !(g_004b5c58->flags_00 & 0x00800000)) {
            if (g_004b5c58->b_06 < 98) {
                g_004b5c58->b_06 += 2;
            } else {
                g_004b5c58->b_06 = 99;
            }
        } else {
            if (g_004b5c58->b_06 < 99) {
                g_004b5c58->b_06++;
            }
        }
        g_004c63cc = 0;
        g_00a68fc4.flags &= ~0x10;
        g_00a68fc4.flags |= 0x08;
        return;
    }

    g_004c6560->f14 = 0;
    if (item != 28 && item != 29 && item != 31 && item != 32) {
        g_00a68fe0 = 300;
        g_00a68fde = (short)item;
        g_00a68fc4.flags &= ~0x2000;
        g_00a68fc4.flags |= 0x1000;
    }

    switch (item) {
    case 22:
        g_004b5c58->inv[22] += 30;
        if (g_004b5c58->inv[22] > 990) {
            g_004b5c58->inv[22] = 990;
        }
        break;

    case 23:
        if (g_00a6900a == 0 && (g_004b5c58->b_14 & 4) != 0) {
            g_00a6900a = 30;
            if (g_00a68fc2 == 2) {
                g_004c6560->f298 &= ~0x18;
                g_004c6560->b30b = 0x7f;
                g_004c6560->b30a = 0x35;
            }
        } else {
            g_004b5c58->inv[23] += 30;
            if (g_004b5c58->inv[23] > 990) {
                g_004b5c58->inv[23] = 990;
            }
        }
        break;

    case 24:
        if (g_00a6900b == 0 && (g_004b5c58->b_14 & 1) != 0) {
            g_00a6900b = 30;
            if (g_00a68fc2 == 1) {
                g_004c6560->f298 &= ~0x18;
                g_004c6560->b30b = 0x7f;
                g_004c6560->b30a = 0x35;
            }
        } else {
            g_004b5c58->inv[24] += 30;
            if (g_004b5c58->inv[24] > 990) {
                g_004b5c58->inv[24] = 990;
            }
        }
        break;

    case 25:
    case 26:
        g_004b5c58->inv[item] += 5;
        if (g_004b5c58->inv[item] > 99) {
            g_004b5c58->inv[item] = 99;
        }
        break;

    case 28:
        g_004c6560->w2c2 += (short)(g_00a362d4[g_004c6560->b2f2].val / 3);
        if (g_004c6560->w2c2 > g_00a362d4[g_004c6560->b2f2].val) {
            g_004c6560->w2c2 = g_00a362d4[g_004c6560->b2f2].val;
        }
        g_00a68fe6 = 0xe6;
        g_00a68fe4 = 0;
        g_00a68fc4.flags &= ~0x0a00;
        g_00a68fc4.flags |= 0x0400;
        break;

    case 29:
        g_00a68fcc += (short)(g_00a362d4[g_004c6560->b2f2].val / 3);
        if (g_00a68fcc > g_00a362d4[g_004c6560->b2f2].val) {
            g_00a68fcc = g_00a362d4[g_004c6560->b2f2].val;
        }
        if (g_004b5c58->inv[31] != 0) {
            fn_424b60(0, 15, 0, g_004c6560->b2f3);
        }
        break;

    case 3:
    case 4:
        g_004b5c58->inv[item]++;
        fn_434c90(g_004c6560);
        break;

    case 7:
    case 8:
    case 9:
        g_004b5c58->inv[item]++;
        fn_434c90(g_004c6560);
        break;

    case 15:
        g_004b5c58->inv[item]++;
        fn_434c90(g_004c6560);
        break;

    case 20:
        if (g_004c6558 == 8) {
            g_00a6900c = g_004c6538;
        }
        g_004b5c58->inv[item]++;
        break;

    case 31:
        if (g_004b5c58->inv[item] == 0) {
            g_004b5c58->inv[item] = 1;
        }
        fn_424b60(0, 15, 0, g_004c6560->b2f3);
        g_00a68fcc = g_00a362d4[g_004c6560->b2f2].val;
        break;

    case 32:
        g_004c6560->w2c2 = g_00a362d4[g_004c6560->b2f2].val;
        g_00a68fe6 = 0xe6;
        g_00a68fe4 = 0;
        g_00a68fc4.flags &= ~0x0a00;
        g_00a68fc4.flags |= 0x0400;
        break;

    case 33:
        g_00a366db = 1;
        break;

    default:
        g_004b5c58->inv[item]++;
        if (g_004b5c58->inv[item] > 99) {
            g_004b5c58->inv[item] = 99;
        }
        break;
    }
}
