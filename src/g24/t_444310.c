/*
 * probes/r_444310/READABLE.c -- Clean C reconstruction of 0x00444310 (1784 B code / 1792 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00444310..0x00444a10 (1784 B code / 1792 B span, TU 24, GAME).
 * - Semantics: Main game-state & input-action dispatcher.
 *   1. Polls input bits via fn_4441e0(bits), dispatches flag 2 to current
 *      g_004b5728[g_004c64a8] slot when status (*g_004b5c58) has bits in
 *      0x14042610 or timed 0x08000000 (> 0x1388 ticks since g_00a69004).
 *   2. When 0x14042610 is set and 0x40000 is clear, steps timed/chained mode
 *      transitions in g_004b5728[] (handling modes 0xe, 0xb, 0x16, 0x15, 0x18,
 *      0x17 via fn_458320/fn_41b490/fn_41b740/fn_41b930) and guards modes 0xf,
 *      0x10, 0x11 via fn_41b210(0).
 *   3. Dispatches edge/repeat input actions for status groups 0x40000, 0x10
 *      (including mode 0x20 repeat counter g_004c6328), 0x600 (mode 4 idle
 *      timeout, mode 0x66/0x67 status bit switches), and 0x2000, returning
 *      exit/transition codes (0, 1, 2, 4, 6) for terminal modes 0x65..0x6c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (1792/1784/1792, differing=0, relocs=132),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Sub444310 {
    u8 pad0[0x10];
    short timer;
} Sub444310;

typedef struct Entry16 {
    Sub444310 *ptr; /* +0x00 */
    u8 b4;          /* +0x04 */
    u8 b5;          /* +0x05 */
    u8 b6;          /* +0x06 */
    u8 b7;          /* +0x07 */
    u8 b8;          /* +0x08 */
    u8 flags9;      /* +0x09 */
    u8 pad_a[2];    /* +0x0a */
    short s_c;      /* +0x0c */
    short s_e;      /* +0x0e */
} Entry16;

extern Entry16 g_004b5728[];
extern u32 *g_004b5c58;
extern u32 g_004c64a4;
extern int g_004c64a8;
extern int g_004c64bc;
extern int g_004c6538;
extern int g_004c6328;
extern int g_00a2c16c;
extern int g_00a2d860;
extern int g_00a69004;

extern char __fastcall fn_41b210(int arg);
extern void __fastcall fn_41b490(Entry16 *e);
extern int __fastcall fn_41b740(int arg);
extern char __fastcall fn_41b930(void);
extern void __fastcall fn_436610(void);
extern void __fastcall fn_4425d0(void *a, void *b, u32 flags);
extern void __fastcall fn_442670(void *b, u32 flags);
extern int __fastcall fn_4441e0(int bits);
extern int __fastcall fn_458320(int arg);

int __fastcall t_444310(void *ctx, int bits)
{
    bits = fn_4441e0(bits);

    if (*g_004b5c58 & 0x14042610) {
        fn_4425d0(ctx, &g_004b5728[g_004c64a8], 2);
        *g_004b5c58 &= ~0x08000000;
    } else if (*g_004b5c58 & 0x08000000) {
        fn_4425d0(ctx, &g_004b5728[g_004c64a8], 2);
        if (g_004c6538 - g_00a69004 > 0x1388) {
            *g_004b5c58 &= ~0x08000000;
        }
    }

    if ((*g_004b5c58 & 0x14042610) && !(*g_004b5c58 & 0x40000)) {
        if (g_004b5728[g_004c64a8].flags9 & 4) {
            if (g_004b5728[g_004c64a8].s_e == g_004b5728[g_004c64a8].s_c) {
                if (g_004c64a8 == 0xe) {
                    int saved = fn_458320(g_00a2c16c);
                    fn_41b490(&g_004b5728[g_004c64a8]);
                    fn_458320(saved);
                }
                if (g_004c64a8 == 0xb) {
                    if (g_004b5728[0xb].ptr->timer != 0) {
                        g_004b5728[0xb].ptr->timer--;
                        return 0;
                    }
                    g_004b5728[0xb].ptr->timer = 0x78;
                    g_004c64a8 = 6;
                    return 0;
                }
                if (g_004c64a8 == 0x16) {
                    if (g_004b5728[0x16].ptr->timer != 0) {
                        g_004b5728[0x16].ptr->timer--;
                        return 0;
                    }
                    g_004b5728[0x16].ptr->timer = 0x3c;
                    return 4;
                }
                if (g_004c64a8 == 0x15) {
                    g_004c64a8 = fn_41b740(g_004b5728[0x10].b7 - 2) ? 6 : 0xd;
                }
                if (g_004b5728[g_004c64a8].flags9 & 8) {
                    g_004c64a8 = g_004b5728[g_004c64a8].b5;
                }
                if (g_004c64a8 == 0x18) {
                    int saved;
                    g_004c64a8 = 0x15;
                    g_004b5728[0x10].b7 = 2;
                    saved = fn_458320(g_00a2c16c);
                    fn_41b490(&g_004b5728[g_004c64a8]);
                    fn_458320(saved);
                    g_004b5728[0x10].b7 = 2;
                    g_004c64a8 = 0x15;
                }
                if (g_004c64a8 == 0x17) {
                    g_004c64a8 = fn_41b930() ? 0x18 : 0x19;
                }
                if (g_004b5728[g_004c64a8].flags9 & 4) {
                    g_004b5728[g_004c64a8].s_c = 0;
                    g_004b5728[g_004c64a8].s_e = 0;
                }
            } else {
                g_004b5728[g_004c64a8].s_e++;
            }
        }
        if (g_004c64a8 == 0xf) {
            if (fn_41b210(0) != 0x10) {
                g_004c64a8 = 0xb;
                return 0;
            }
        }
        if (g_004c64a8 == 0x10 || g_004c64a8 == 0x11) {
            if (fn_41b210(0) != 1) {
                g_004c64a8 = 0xb;
                return 0;
            }
        }
    }

    if (*g_004b5c58 & 0x40000) {
        if ((bits & 0x10) && !(g_004c64a4 & 0x10)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 4);
        } else if ((bits & 0x40) && !(g_004c64a4 & 0x40)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 8);
        } else if ((bits & 0x4000) && !(g_004c64a4 & 0x4000)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x10);
        } else if ((bits & 0x1000) && !(g_004c64a4 & 0x1000)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x20);
        } else {
            if ((bits & 0x80) && !(g_004c64a4 & 0x80)) {
                fn_442670(&g_004b5728[g_004c64a8], 0x80);
            } else if ((bits & 0x20) && !(g_004c64a4 & 0x20)) {
                fn_442670(&g_004b5728[g_004c64a8], 0x40);
            }
        }
        g_004c64a4 = bits;
    }

    if (*g_004b5c58 & 0x10) {
        if (g_004c64a8 == 0x20) {
            if (bits & 0x10) {
                if (g_004c64a4 & 0x10) {
                    if (++g_004c6328 > 4) {
                        g_004c6328 = 0;
                        fn_4425d0(ctx, &g_004b5728[0x20], 4);
                    }
                } else {
                    g_004c6328 = 0;
                    fn_4425d0(ctx, &g_004b5728[0x20], 4);
                }
            } else if (bits & 0x40) {
                if (g_004c64a4 & 0x40) {
                    if (++g_004c6328 > 4) {
                        g_004c6328 = 0;
                        fn_4425d0(ctx, &g_004b5728[0x20], 8);
                    }
                } else {
                    g_004c6328 = 0;
                    fn_4425d0(ctx, &g_004b5728[0x20], 8);
                }
            }
        }
        if ((bits & 0x10) && !(g_004c64a4 & 0x10)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 4);
        } else if ((bits & 0x40) && !(g_004c64a4 & 0x40)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 8);
        } else if (bits & 0x80) {
            if (g_004c64a4 & 0x80) {
                if (++g_004c6328 > 4) {
                    g_004c6328 = 0;
                    fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x80);
                }
            } else {
                g_004c6328 = 0;
                fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x80);
            }
        } else if (bits & 0x20) {
            if (g_004c64a4 & 0x20) {
                if (++g_004c6328 > 4) {
                    g_004c6328 = 0;
                    fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x40);
                }
            } else {
                g_004c6328 = 0;
                fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x40);
            }
        } else if ((bits & 0x4000) && !(g_004c64a4 & 0x4000)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x10);
        } else if ((bits & 0x1000) && !(g_004c64a4 & 0x1000)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x20);
            if (g_004c64a8 == 0x22) {
                bits = g_004c64a4 | 8;
            }
        } else if ((bits & 0x8000) && !(g_004c64a4 & 0x8000)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x400);
        } else if ((bits & 0x2000) && !(g_004c64a4 & 0x2000)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x800);
        } else if (bits == 8 && !(bits & g_004c64a4) && g_004c64a8 == 0x22) {
            fn_442670(&g_004b5728[0x22], 0x20);
        }

        g_004c64a4 = bits;
        if (g_004c64a8 == 0x64) {
            g_004c64bc = -0x301;
            fn_436610();
        }
        if (g_004c64a8 == 0x65) {
            g_004c64a4 = 0;
            fn_436610();
            return 1;
        }
        if (g_004c64a8 == 0x6c) {
            g_004c64a4 = 0;
            return 6;
        }
    }

    if (*g_004b5c58 & 0x600) {
        if (g_004c64a8 == 4) {
            int dt = g_004c6538 - g_00a2d860;
            if (dt > 0x4e20) {
                fn_4425d0(ctx, &g_004b5728[4], 0x10);
            } else if (dt < 0x3e8) {
                return 0;
            }
        }
        if ((bits & 0x4000) && (g_004c64a4 & 0x4000) != 0x4000) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x10);
            g_004c64a4 = bits;
        }
        if (g_004c64a8 == 0x66) {
            *g_004b5c58 |= 0x800;
            *g_004b5c58 &= ~0x200;
            g_004c64a4 = 0;
        }
        if (g_004c64a8 == 0x67) {
            *g_004b5c58 |= 0x800;
            *g_004b5c58 &= ~0x400;
            g_004c64a4 = 0;
            return 2;
        }
    }

    if (*g_004b5c58 & 0x2000) {
        if ((bits & 0x10) && !(g_004c64a4 & 0x10)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 4);
            g_004c64a4 = bits;
            return 0;
        }
        if ((bits & 0x40) && !(g_004c64a4 & 0x40)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 8);
            g_004c64a4 = bits;
            return 0;
        }
        if ((bits & 0x4000) && !(g_004c64a4 & 0x4000)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x10);
        } else if (bits == 8 && !(bits & g_004c64a4)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x10);
        } else if ((bits & 0x1000) && !(g_004c64a4 & 0x1000)) {
            fn_4425d0(ctx, &g_004b5728[g_004c64a8], 0x20);
        }
        g_004c64a4 = bits;
        if (g_004c64a8 == 0x67) {
            g_004c64a4 = 0;
            return 2;
        }
        if (g_004c64a8 == 0x69 || g_004c64a8 == 0x6a) {
            g_004c64a4 = 0;
            return 4;
        }
        if (g_004c64a8 == 0x6c) {
            g_004c64a4 = 0;
            return 6;
        }
        if (g_004c64a8 == 0x65) {
            g_004c64a4 = 0;
            return 1;
        }
    }

    return 0;
}
