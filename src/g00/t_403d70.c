/* PORT NOTES:
 * Target: PC.EXE VA 0x00403d70..0x00405170 (5117 B code / 5120 B span, TU 0, GAME).
 * Front-end input handler: polls the pad (fn_405390/fn_4025a0), navigates the
 * menu bank array g_004ae370[] selected by g_004c6334, edits the highlighted
 * entry, and pushes settings into the player/audio state block g_004b5c58.
 * Confirm/cancel actions are dispatched on the current entry's action word.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * Verified exact match (0 differing bytes, 402 relocs, lawcheck CLEAN, PLANT OK).
 */

#include <windows.h>
#include <string.h>
#pragma intrinsic(memcpy)

typedef struct BankEntry {
    unsigned char pad00[4];
    unsigned int flags04;      /* +0x04 */
    unsigned char pad08[6];
    unsigned short action;     /* +0x0e */
    short value;               /* +0x10 */
    unsigned char pad12[10];
} BankEntry;                   /* 0x1c */

typedef struct BankSlot {
    BankEntry *entries;        /* +0x00 */
    unsigned char count;       /* +0x04 */
    unsigned char curAction;   /* +0x05 */
    unsigned char pad06;
    unsigned char flag;        /* +0x07 */
    unsigned char pad08[8];
} BankSlot;                    /* 0x10 */

typedef struct VideoModeOut {
    short modeIndex;
    short modeCount;
    short width;
    short height;
} VideoModeOut;

typedef struct MenuEntry {
    unsigned char pad00[0x2a];
    short field2a;             /* +0x2a */
} MenuEntry;

typedef struct PlayerState {
    unsigned int flags00;      /* +0x00 */
    unsigned char f04;         /* +0x04 */
    unsigned char f05;         /* +0x05 */
    unsigned char pad06[2];
    short f08;                 /* +0x08 */
    short f0a;                 /* +0x0a */
    unsigned char pad0c[8];
    unsigned char f14;         /* +0x14 */
    unsigned char f15;         /* +0x15 */
    unsigned char pad16;
    unsigned char f17;         /* +0x17 */
    unsigned char pad18[2];
    short f1a;                 /* +0x1a */
    unsigned char pad1c[8];
    short f24;                 /* +0x24 */
    unsigned char pad26[0x14];
    short f3a;                 /* +0x3a */
    short f3c;
    short f3e;
    short f40;
    short f42;
    short f44;
    short f46;
    short f48;
    short f4a;
    short f4c;
    short f4e;
    unsigned char pad50[6];
    short f56;                 /* +0x56 */
    unsigned char pad58[8];
    unsigned char f60;         /* +0x60 */
    unsigned char pad61;
    unsigned char f62;         /* +0x62 */
    unsigned char pad63;
    unsigned int f64;          /* +0x64 */
    short f68;                 /* +0x68 */
} PlayerState;

extern BankSlot g_004ae370[];
extern MenuEntry *g_004ae460;
extern PlayerState *g_004b5c58;
extern int g_004c6324;
extern unsigned int g_004c6328;
extern int g_004c6334;
extern int g_004c6338;
extern int g_004c633c;
extern int g_004c6340;
extern void *g_004c6344;
extern void *g_004c6348;
extern unsigned char g_004c634c;
extern int g_004c6354;

extern short g_00a6a988;
extern short g_00a6a98a;
extern short g_00a6a99c;
extern short g_00a6a99e;
extern unsigned char g_00a6a9a8;
extern unsigned char g_00a6adc4;
extern short g_00a6adc6;
extern short g_00a6adc8;
extern short g_00a6adca;
extern unsigned char g_00a6afc0;
extern unsigned char g_00a70120;
extern unsigned char g_00a701d5;
extern unsigned char g_00a704a0;
extern unsigned char g_00a704a1;
extern unsigned char g_00a705b0;
extern unsigned char g_00a6aa44[];

extern int __fastcall fn_405390(void);
extern int __fastcall fn_4025a0(void);
extern void __fastcall fn_401270(int value);
extern void __fastcall fn_401340(short a, short b);
extern void __fastcall fn_402530(int a, int b);
extern void __fastcall fn_403a90(void);
extern void __fastcall fn_403b90(void);
extern void __fastcall fn_406450(void *self);
extern void __fastcall fn_406580(void *obj, int val);
extern int __fastcall fn_406980(void);
extern void __fastcall fn_406990(int arg);
extern void __fastcall fn_44d7b0(void);
extern void __fastcall fn_44d7e0(void);
extern void __fastcall fn_44d810(void);
extern void __fastcall fn_44d830(void);
extern int __fastcall fn_459b70(VideoModeOut *out);
extern void __fastcall fn_459c00(int val);

void __fastcall t_403d70(void)
{
    unsigned int input;
    BankSlot *slot;

    slot = &g_004ae370[g_004c6334];
    input = fn_405390();
    if (fn_4025a0()) {
        g_004c6324 = input;
        return;
    }

    if ((input & 0x4000) && !(g_004c6324 & 0x4000)) {
        if (g_004c6334 == 15 && g_004c6338 == 0) {
            fn_406990(fn_406980() ^ 1);
            if (fn_406980())
                g_004ae460->field2a = 0x11;
            else
                g_004ae460->field2a = 0x10;
            g_004c6324 = input;
            return;
        }
        if (g_004c6334 == 16 || g_004c6334 == 17) {
            if (g_004c6354 == 0)
                fn_402530(0, 0);
            g_004c6324 = input;
            return;
        }
    }

    if (g_004c6334 == 14 && g_004c6338 == 2) {
        VideoModeOut vm;
        int modeCount;
        fn_459b70(&vm);
        modeCount = vm.modeCount;
        if ((input & 0x80) && !(g_004c6324 & 0x80)) {
            if (slot->entries[g_004c6338].value > 0)
                slot->entries[g_004c6338].value--;
        } else if ((input & 0x20) && !(g_004c6324 & 0x20)) {
            if ((int)slot->entries[g_004c6338].value < modeCount - 1)
                slot->entries[g_004c6338].value++;
        }
        fn_459c00(slot->entries[g_004c6338].value);
    }

    if ((input & 0x10) && !(g_004c6324 & 0x10)) {
        int idx;
        for (idx = g_004c6338 - 1; idx >= 0; idx--) {
            if ((slot->entries[idx].flags04 & 1) && !(slot->entries[idx].flags04 & 0x400)) {
                g_004c6338 = idx;
                fn_406450(g_004c6344);
                break;
            }
        }
        if (g_004c6334 == 10) {
            if (g_00a6a98a != 0) {
                g_00a6a98a--;
                g_00a6a99e--;
            }
        }
        g_004c6324 = input;
        return;
    }

    if ((input & 0x40) && !(g_004c6324 & 0x40)) {
        int idx;
        for (idx = g_004c6338 + 1; idx < (int)slot->count; idx++) {
            if ((slot->entries[idx].flags04 & 1) && !(slot->entries[idx].flags04 & 0x400)) {
                g_004c6338 = idx;
                fn_406450(g_004c6344);
                break;
            }
        }
        if (g_004c6334 == 10) {
            if (g_00a6a98a < 0x28) {
                g_00a6a98a++;
                g_00a6a99e++;
            }
        }
        g_004c6324 = input;
        return;
    }

    if ((input & 0x4000) && !(g_004c6324 & 0x4000)) {
        unsigned short action;
        int act;

        if (g_004c6338 == -1)
            return;
        slot->flag = (unsigned char)g_004c6338;
        action = (unsigned short)slot->entries[g_004c6338].action;
        if (action != 0) {
            act = action;
            if (act <= 14) {
                if (act != 14) {
                    if (act != 9)
                        goto default_action;
                g_00a6adca = g_004b5c58->f08;
                g_00a6adc8 = g_004b5c58->f0a;
                g_00a6adc6 = g_004b5c58->f68;
                g_004c6324 = input;
                g_004c6334 = 9;
                fn_403a90();
                fn_403b90();
                fn_406450(g_004c6348);
                return;

                } else {
                if (g_004c6334 == 9) {
                    g_004b5c58->f0a = g_00a6adc8;
                    g_004b5c58->f08 = g_00a6adca;
                    g_004b5c58->f68 = g_00a6adc6;
                    fn_406580(g_004c6344, (int)g_004b5c58->f0a * 128 - 1);
                    fn_406580(g_004c6348, (int)g_004b5c58->f0a * 128 - 1);
                    g_004c6334 = 14;
                    g_004c6324 = input;
                    goto menu_action_done;
                } else if (g_004c6334 == 10) {
                    g_004b5c58->f04 = (unsigned char)g_00a6a988;
                    g_004b5c58->f05 = (unsigned char)g_00a6a98a;
                    g_004c6324 = input;
                    g_004c6334 = 14;
                    goto menu_action_done;
                }
                goto default_action;

                }
            } else {
                switch (act) {
            case 0x400:
                if (g_004c634c != 0 && g_004c6334 != 12) {
                    g_004c6324 = input;
                    fn_406450(g_004c6348);
                    g_004c6334 = 12;
                    goto cancel_action_done;
                }
                g_004c6340 = g_004c633c;
                fn_44d7b0();
                fn_44d7e0();
                fn_44d830();
                fn_44d810();
                if (g_00a6adc4 != 0) {
                    int i;
                    for (i = 0; i < (int)g_00a6adc4; i++)
                        g_004b5c58->f64 |= (1 << (i + 16)) + (1 << i);
                    g_004b5c58->f17 |= 1;
                }
                if (g_00a6a9a8 != 0) {
                    g_004b5c58->flags00 |= 0x1000000;
                    g_004b5c58->f17 |= 2;
                }
                if (g_00a704a0 != 0) {
                    g_004b5c58->flags00 |= 0x40000000;
                    g_004b5c58->f17 |= 4;
                }
                if (g_00a705b0 != 0) {
                    g_004b5c58->f56 = 1;
                    g_004b5c58->f17 |= 8;
                }
                if (g_00a704a1 != 0) {
                    g_004b5c58->f14 = 7;
                    g_004b5c58->f44 = 0x3de;
                    g_004b5c58->f46 = 0x3de;
                    g_004b5c58->f48 = 0x3de;
                    g_004b5c58->f17 |= 0x10;
                }
                if (g_00a6afc0 != 0) {
                    int j;
                    g_004b5c58->f42 = 0x63;
                    g_004b5c58->f1a = 0x63;
                    g_004b5c58->f4a = 0x63;
                    g_004b5c58->f4c = 0x63;
                    g_004b5c58->f4e = 0x63;
                    for (j = 0; j < 0xf; j++)
                        *(short *)((unsigned char *)g_004b5c58 + 0x1c + j * 2) = 1;
                    g_004b5c58->f3a = 0;
                    g_004b5c58->f3c = 0;
                    g_004b5c58->f3e = 0;
                    g_004b5c58->f40 = 0;
                    g_004b5c58->f24 = 0;
                    g_004b5c58->f17 |= 0x20;
                }
                if (g_004b5c58->f62 & 1) {
                    if (g_00a70120 != 0) {
                        g_004b5c58->f17 |= 0x40;
                        g_004b5c58->f60 = 3;
                    } else {
                        g_004b5c58->f60 = 2;
                    }
                } else {
                    g_004b5c58->f60 = 0xff;
                }
                g_00a701d5 = 1;
                fn_406450(g_004c6348);
                g_004b5c58->flags00 &= 0xfffffff7;
                goto after_action;

            case 0x800:
                g_004c6340 = g_004c633c;
                memcpy(g_004b5c58, g_00a6aa44 + g_004c6338 * 128, 0x6c);
                if (g_004b5c58->f62 & 1) {
                    g_004b5c58->f60 = 2;
                } else {
                    g_004b5c58->f60 = 0xff;
                }
                g_00a701d5 = 1;
                fn_406450(g_004c6348);
                g_004b5c58->flags00 &= 0xfffffff7;
                goto after_action;

            case 0x1000:
                g_004b5c58->f60 = 4;
                g_00a701d5 = 1;
                fn_406450(g_004c6348);
                goto after_action;

            case 0x2000:
                g_004b5c58->f60 = 0xc0;
                g_00a701d5 = 1;
                fn_406450(g_004c6348);
                goto after_action;

            case 0x4000:
                g_004b5c58->f60 = 0xe0;
                g_00a701d5 = 1;
                fn_406450(g_004c6348);
                goto after_action;

            default:
            default_action:
                g_004c6324 = input;
                g_004c6334 = (unsigned short)slot->entries[g_004c6338].action;
                fn_403a90();
                fn_403b90();
                fn_406450(g_004c6348);
                if (g_004c6334 == 2)
                    fn_401270(1);
                if (g_004c6334 == 14) {
                    fn_401270(2);
                    return;
                }            }
                return;
            }
        }
    }

after_action:
    if ((input & 0x80) && !(g_004c6324 & 0x80)) {
        unsigned int fl = slot->entries[g_004c6338].flags04;

        if (fl & 0x80) {
            g_004c6324 = input;
            if (g_004b5c58->flags00 & 0x800000) {
                g_004b5c58->flags00 &= 0xff7fffff;
                g_004b5c58->flags00 |= 0x2000000;
                goto apply_and_ret;
            } else if (g_004b5c58->flags00 & 0x2000000) {
                g_004b5c58->flags00 &= 0xff7fffff;
                g_004b5c58->flags00 &= 0xfdffffff;
                goto apply_and_ret;
            }
            return;
        } else if (fl & 0x100) {
            g_004c6324 = input;
            if (g_004b5c58->f62 & 1) {
                g_004b5c58->f62 &= 0xfe;
                goto apply_and_ret;
            }
            return;
        } else {
            if (g_004c6334 == 10 && g_00a6a988 > (short)0xfff6) {
                g_00a6a988--;
                g_00a6a99c--;
                g_004c6324 = input;
                return;
            }
            if (fl & 0x40000) {
                g_004c6324 = input;
                if (g_00a6adc4 > 0)
                    g_00a6adc4--;
                fn_403a90();
                fn_406450(g_004c6344);
                return;
            } else if (fl & 0x80000) {
                if (g_00a6a9a8 == 0)
                    return;
                g_00a6a9a8 = 0;
                goto apply_and_ret;
            } else if (fl & 0x100000) {
                if (g_00a704a0 == 0)
                    return;
                g_00a704a0 = 0;
                goto apply_and_ret;
            } else if (fl & 0x200000) {
                if (g_00a705b0 == 0)
                    return;
                g_00a705b0 = 0;
                goto apply_and_ret;
            } else if (fl & 0x400000) {
                if (g_00a704a1 == 0)
                    return;
                g_00a704a1 = 0;
                goto apply_and_ret;
            } else if (fl & 0x800000) {
                if (g_00a6afc0 == 0)
                    return;
                g_00a6afc0 = 0;
                goto apply_and_ret;
            } else if (fl & 0x1000000) {
                if (g_00a70120 == 0)
                    return;
                g_00a70120 = 0;
                goto apply_and_ret;
            }
        }
    }

    if (input & 0x20) {
        if (++g_004c6328 > 10 || !(g_004c6324 & 0x20)) {
            unsigned int fl = slot->entries[g_004c6338].flags04;

            if (fl & 0x2000000) {
                int vol;
                g_004c6324 = input;
                vol = (int)(unsigned char)g_004b5c58->f15;
                vol = vol * 10;
                vol = vol / 100;
                if (vol < 10) {
                    int nv = vol + 1;
                    nv = nv * 100 / 10;
                    g_004b5c58->f15 = (unsigned char)nv;
                    fn_403a90();
                }
            }
            if (slot->entries[g_004c6338].flags04 & 0x800) {
                g_00a6adca += 2;
                if (g_00a6adca > 0x80) {
                    g_00a6adca = 0x80;
                } else if (g_00a6adca % 10 == 0) {
                    fn_406450(g_004c6344);
                }
                fn_401340(g_00a6adca * 128 - 1, g_00a6adca * 128 - 1);
            }
            if (slot->entries[g_004c6338].flags04 & 0x1000) {
                g_00a6adc8 += 2;
                if (g_00a6adc8 > 0x80) {
                    g_00a6adc8 = 0x80;
                } else if (g_00a6adc8 % 10 == 0) {
                    fn_406580(g_004c6344, (int)g_00a6adc8 * 128 - 1);
                    fn_406580(g_004c6348, (int)g_00a6adc8 * 128 - 1);
                    fn_406450(g_004c6344);
                }
            }
            if (slot->entries[g_004c6338].flags04 & 0x10000000) {
                g_00a6adc6 += 2;
                if (g_00a6adc6 > 0x80) {
                    g_00a6adc6 = 0x80;
                } else if (g_00a6adc6 % 10 == 0) {
                    fn_406450(g_004c6344);
                }
            }
        }
    } else if (input & 0x80) {
        if (++g_004c6328 > 10 || !(g_004c6324 & 0x80)) {
            unsigned int fl = slot->entries[g_004c6338].flags04;

            if (fl & 0x2000000) {
                int vol;
                g_004c6324 = input;
                vol = (int)(unsigned char)g_004b5c58->f15;
                vol = vol * 10;
                vol = vol / 100;
                if (vol != 0) {
                    int nv = vol * 100 - 100;
                    nv = nv / 10;
                    g_004b5c58->f15 = (unsigned char)nv;
                    fn_403a90();
                }
            }
            if (slot->entries[g_004c6338].flags04 & 0x800) {
                g_00a6adca -= 2;
                if (g_00a6adca < 0) {
                    g_00a6adca = 0;
                    fn_401340(0, 0);
                } else if (g_00a6adca == 0) {
                    fn_401340(0, 0);
                } else {
                    if (g_00a6adca % 10 == 0)
                        fn_406450(g_004c6344);
                    fn_401340(g_00a6adca * 128 - 1, g_00a6adca * 128 - 1);
                }
            }
            if (slot->entries[g_004c6338].flags04 & 0x10000000) {
                g_00a6adc6 -= 2;
                if (g_00a6adc6 < 0) {
                    g_00a6adc6 = 0;
                } else if (g_00a6adc6 % 10 == 0) {
                    fn_406450(g_004c6344);
                }
            }
            if (slot->entries[g_004c6338].flags04 & 0x1000) {
                g_00a6adc8 -= 2;
                if (g_00a6adc8 < 0) {
                    g_00a6adc8 = 0;
                    fn_406580(g_004c6344, 0);
                    fn_406580(g_004c6348, 0);
                } else if (g_00a6adc8 % 10 == 0) {
                    if (g_00a6adc8 == 0) {
                        fn_406580(g_004c6344, 0);
                        fn_406580(g_004c6348, 0);
                    } else {
                        fn_406580(g_004c6344, (int)g_00a6adc8 * 128 - 1);
                        fn_406580(g_004c6348, (int)g_00a6adc8 * 128 - 1);
                        fn_406450(g_004c6344);
                    }
                }
            }
        }
    } else {
        g_004c6328 = 0;
    }

    if ((input & 0x20) && !(g_004c6324 & 0x20)) {
        unsigned int fl = slot->entries[g_004c6338].flags04;

        if (fl & 0x80) {
            g_004c6324 = input;
            if (!(g_004b5c58->flags00 & 0x800000) && !(g_004b5c58->flags00 & 0x2000000)) {
                g_004b5c58->flags00 |= 0x2000000;
                g_004b5c58->flags00 &= 0xff7fffff;
                goto apply_and_ret;
            } else if (!(g_004b5c58->flags00 & 0x800000)) {
                g_004b5c58->flags00 &= 0xfdffffff;
                g_004b5c58->flags00 |= 0x800000;
                goto apply_and_ret;
            }
            return;
        } else if (fl & 0x100) {
            g_004c6324 = input;
            if (!(g_004b5c58->f62 & 1)) {
                g_004b5c58->f62 |= 1;
                goto apply_and_ret;
            }
            return;
        } else {
            if (g_004c6334 == 10 && g_00a6a988 < 0x14) {
                g_004c6324 = input;
                g_00a6a988++;
                g_00a6a99c++;
                return;
            }
            if (fl & 0x40000) {
                g_004c6324 = input;
                if (g_00a6adc4 < 0x0f)
                    g_00a6adc4++;
                fn_403a90();
                fn_406450(g_004c6344);
                return;
            } else if (fl & 0x80000) {
                if (g_00a6a9a8 != 0)
                    return;
                g_00a6a9a8 = 1;
                goto apply_and_ret;
            } else if (fl & 0x100000) {
                if (g_00a704a0 != 0)
                    return;
                g_00a704a0 = 1;
                goto apply_and_ret;
            } else if (fl & 0x200000) {
                if (g_00a705b0 != 0)
                    return;
                g_00a705b0 = 1;
                goto apply_and_ret;
            } else if (fl & 0x400000) {
                if (g_00a704a1 != 0)
                    return;
                g_00a704a1 = 1;
                goto apply_and_ret;
            } else if (fl & 0x800000) {
                if (g_00a6afc0 != 0)
                    return;
                g_00a6afc0 = 1;
                goto apply_and_ret;
            } else if (fl & 0x1000000) {
                if (g_00a70120 != 0)
                    return;
                g_00a70120 = 1;
                goto apply_and_ret;
            }
        }
    }

    if ((input & 8) && !(g_004c6324 & 8)) {
        unsigned short action;

        if (g_004c6338 == -1)
            return;
        slot->flag = (unsigned char)g_004c6338;
        action = (unsigned short)slot->entries[g_004c6338].action;
        if (action != 0) {
            switch (action) {
            case 9:
                g_00a6adca = g_004b5c58->f08;
                g_00a6adc8 = g_004b5c58->f0a;
                g_00a6adc6 = g_004b5c58->f68;
                g_004c6324 = input;
                g_004c6334 = 9;
                fn_403a90();
                fn_403b90();
                fn_406450(g_004c6348);
                return;

            case 14:
                if (g_004c6334 == 9) {
                    g_004b5c58->f0a = g_00a6adc8;
                    g_004b5c58->f08 = g_00a6adca;
                    g_004b5c58->f68 = g_00a6adc6;
                    fn_406580(g_004c6344, (int)g_004b5c58->f0a * 128 - 1);
                    fn_406580(g_004c6348, (int)g_004b5c58->f0a * 128 - 1);
                    g_004c6324 = input;
                    g_004c6334 = 14;
                    goto menu_action_done;
                }
                goto confirm_action;

            case 0x400:
                if (g_004c634c != 0 && g_004c6334 != 12) {
                    g_004c6324 = input;
                    fn_406450(g_004c6348);
                    g_004c6334 = 12;
                    goto cancel_action_done;
                }
                g_004c6340 = g_004c633c;
                if (g_004b5c58->f62 & 1) {
                    if (g_00a70120 != 0) {
                        g_004b5c58->f17 |= 0x40;
                        g_004b5c58->f60 = 3;
                    } else {
                        g_004b5c58->f60 = 2;
                    }
                } else {
                    g_004b5c58->f60 = 0xff;
                }
                fn_44d7b0();
                fn_44d7e0();
                fn_44d830();
                fn_44d810();
                if (g_00a6adc4 != 0) {
                    int i;
                    for (i = 0; i < (int)g_00a6adc4; i++)
                        g_004b5c58->f64 |= (1 << (i + 16)) + (1 << i);
                    g_004b5c58->f17 |= 1;
                }
                if (g_00a6a9a8 != 0) {
                    g_004b5c58->flags00 |= 0x1000000;
                    g_004b5c58->f17 |= 2;
                }
                if (g_00a704a0 != 0) {
                    g_004b5c58->flags00 |= 0x40000000;
                    g_004b5c58->f17 |= 4;
                }
                if (g_00a705b0 != 0) {
                    g_004b5c58->f56 = 1;
                    g_004b5c58->f17 |= 8;
                }
                if (g_00a704a1 != 0) {
                    g_004b5c58->f14 = 7;
                    g_004b5c58->f44 = 0x3de;
                    g_004b5c58->f46 = 0x3de;
                    g_004b5c58->f48 = 0x63;
                    g_004b5c58->f17 |= 0x10;
                }
                if (g_00a6afc0 != 0) {
                    int j;
                    g_004b5c58->f42 = 0x63;
                    g_004b5c58->f1a = 0x63;
                    g_004b5c58->f4a = 0x63;
                    g_004b5c58->f4c = 0x63;
                    g_004b5c58->f4e = 0x63;
                    for (j = 0; j < 0xf; j++)
                        *(short *)((unsigned char *)g_004b5c58 + 0x1c + j * 2) = 1;
                    g_004b5c58->f3a = 0;
                    g_004b5c58->f3c = 0;
                    g_004b5c58->f3e = 0;
                    g_004b5c58->f40 = 0;
                    g_004b5c58->f17 |= 0x20;
                }
                g_00a701d5 = 1;
                fn_406450(g_004c6348);
                g_004b5c58->flags00 &= 0xfffffff7;
                goto confirm_action;

            case 0x800:
                g_004c6340 = g_004c633c;
                memcpy(g_004b5c58, g_00a6aa44 + g_004c6338 * 128, 0x6c);
                if (g_004b5c58->f62 & 1) {
                    g_004b5c58->f60 = 2;
                } else {
                    g_004b5c58->f60 = 0xff;
                }
                g_004b5c58->flags00 &= 0xfffffff7;
                g_00a701d5 = 1;
                fn_406450(g_004c6348);
                goto confirm_action;

            case 0x1000:
                g_004b5c58->f60 = 4;
                g_00a701d5 = 1;
                fn_406450(g_004c6348);
                goto confirm_action;

            default:
                g_004c6324 = input;
                g_004c6334 = (unsigned short)slot->entries[g_004c6338].action;
                fn_403a90();
                fn_403b90();
                fn_406450(g_004c6348);
                if (g_004c6334 == 2)
                    fn_401270(0);
                if (g_004c6334 == 14) {
                    fn_401270(2);
                    return;
                }
                return;
            }
        }
    }

confirm_action:
    if ((input & 0x1000) && !(g_004c6324 & 0x1000)) {
        if (slot->curAction != 0) {
            slot->flag = 0;
            if (g_004c6334 == 9 && slot->curAction == 14) {
                fn_406580(g_004c6344, (int)g_004b5c58->f0a * 128 - 1);
                fn_406580(g_004c6348, (int)g_004b5c58->f0a * 128 - 1);
            }
            if (g_004c6334 == 10 && slot->curAction == 14) {
                g_00a6a988 = (short)(signed char)g_004b5c58->f04;
                g_00a6a98a = (short)(signed char)g_004b5c58->f05;
                g_00a6a99c = (short)(signed char)g_004b5c58->f04;
                g_00a6a99e = (short)(signed char)g_004b5c58->f05;
            }
            g_004c6324 = input;
            g_004c6334 = (int)slot->curAction;
            fn_403a90();
            fn_403b90();
            if (g_004c6334 == 13)
                fn_401270(0);
            fn_406450(g_004c6348);
            return;
        }
    }
    g_004c6324 = input;
    return;

menu_action_done:
    fn_403a90();
    fn_403b90();
    fn_406450(g_004c6348);
    fn_401270(2);
    return;

cancel_action_done:
    fn_401270(0);
    fn_403a90();
    fn_403b90();
    return;

apply_and_ret:
    fn_403a90();
    fn_406450(g_004c6348);
    return;
}
