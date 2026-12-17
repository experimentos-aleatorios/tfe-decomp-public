/*
 * probes/r_434c90/READABLE.c -- Clean C reconstruction of 0x00434c90..0x00434de0 (334 B code / 336 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434c90..0x00434de0 (334 B code / 336 B span, merged census rows
 *   0x00434c90 [144 B] + 0x00434d20 [192 B], TU 17, GAME).
 * - Semantics: Handles level completion progression: clears level-specific counters for
 *   levels 4 and 14, awards 1 or 2 bonus lives (capped at 99) and sets g_00a68fc4 |= 8
 *   when both fn_434ac0() and fn_434a90() return 100, updates completion bitmask
 *   g_004b5c58->mask_64 (switching to ending state 4 when all 32 bits are set), otherwise
 *   invokes fn_436590/fn_4424f0/fn_4423d0/fn_42f7b0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 336/336 B merged span (334 B code), 0 differing bytes, 28/28 relocs exact,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SaveState434c90 {
    unsigned int flags_00;
    unsigned char pad_04[2];
    unsigned char lives_06;
    unsigned char pad_07[0x1d];
    short f24;
    unsigned char pad_26[4];
    short f2a;
    unsigned char pad_2c[0x38];
    unsigned int mask_64;
} SaveState434c90;

typedef struct Actor434c90 {
    unsigned char pad_00[0x2f2];
    unsigned char type_2f2;
} Actor434c90;

typedef struct MenuEntry434c90 {
    unsigned char data[0x10];
} MenuEntry434c90;

extern MenuEntry434c90 g_004b5728[];
extern SaveState434c90 *g_004b5c58;
extern int g_004c63cc;
extern int g_004c64a8;
extern short g_004c6558;
extern Actor434c90 *g_004c6560;
extern int g_00a371a4;
extern short g_00a37cb6;
extern unsigned short g_00a68fc4;

extern void __fastcall fn_42e740(int snd, int vol, int a3, int a4);
extern void __fastcall fn_42f7b0(void *arg);
extern int __fastcall fn_434a90(void);
extern int __fastcall fn_434ac0(void);
extern void __fastcall fn_436590(void);
extern void __fastcall fn_4423d0(MenuEntry434c90 *e, int sz);
extern void __fastcall fn_4424f0(MenuEntry434c90 *e);

void __fastcall t_434c90(void *arg)
{
    if (g_004c6558 == 4) {
        g_004b5c58->f24 = 0;
    }
    if (g_004c6558 == 14) {
        g_004b5c58->f2a = 0;
    }

    if (fn_434ac0() == 100 && fn_434a90() == 100) {
        fn_42e740(g_00a37cb6, 0x2666, 2, 0);
        if ((g_004b5c58->flags_00 & 0x2800000) == 0) {
            if (g_004b5c58->lives_06 < 0x62) {
                g_004b5c58->lives_06 += 2;
            } else {
                g_004b5c58->lives_06 = 0x63;
            }
        } else {
            if (g_004b5c58->lives_06 < 0x63) {
                g_004b5c58->lives_06++;
            }
        }
        g_00a68fc4 |= 8;
        g_004c63cc = 0;
    }

    if (g_004c6560->type_2f2 < 2) {
        g_004b5c58->mask_64 |= (1 << g_004c6558);
    } else {
        g_004b5c58->mask_64 |= (1 << (g_004c6558 + 16));
        if (g_004c6558 == 15) {
            g_004b5c58->mask_64 &= ~0x8000;
        }
    }

    if (g_004b5c58->mask_64 == 0xffffffff) {
        g_004b5c58->flags_00 |= 0x202000;
        g_00a371a4 = 4;
        return;
    }

    fn_436590();
    g_004c64a8 = 6;
    fn_4424f0(&g_004b5728[6]);
    fn_4423d0(&g_004b5728[g_004c64a8], 0x10);
    fn_42f7b0(arg);
}
