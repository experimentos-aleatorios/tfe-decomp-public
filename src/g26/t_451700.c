/*
 * src/g26/t_451700.c -- Clean C reconstruction of 0x00451700 (1,113 B code / 1,120 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00451700..0x00451b60 (TU 26).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: Top-level per-frame game/level loop. Initializes engine subsystems
 *   and heap (fn_408e40(base, size)), then dispatches on g_004b5c58->state
 *   (0xe0 exits; 1/2/3/4/0x40/0x60/0x80 run mode handlers; 0xff starts a frame
 *   session, optionally reloads checkpoint flags/level from f63, and runs the
 *   inner level loop while state == 0).
 * - Verification: 1,120/1,120 B, 0 differing bytes, 119 relocs, /W3 0 warnings,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */
#include <string.h>

typedef struct Entry4ae6f4 {
    signed char a;
    signed char b;
    unsigned char idx;
    unsigned char pad[5];
} Entry4ae6f4;

typedef struct Snapshot {
    unsigned int flags;              /* +0x00 */
    unsigned char pad04[0x5c];
    unsigned char state;             /* +0x60 */
    unsigned char f61;               /* +0x61 */
    unsigned char f62;               /* +0x62 */
    signed char f63;                 /* +0x63 */
    unsigned int f64;                /* +0x64 */
    unsigned char pad68[4];          /* +0x68 */
} Snapshot;

typedef struct Obj432c50 {
    unsigned char pad_00_247[0x248];
    unsigned char flags248;
    unsigned char pad_249_2c1[0x2C2 - 0x249];
    unsigned short w2c2;
    unsigned char pad_2c4_2f1[0x2F2 - 0x2C4];
    unsigned char b2f2;
} Obj432c50;

extern Snapshot *g_004b5c58;
extern int g_004c6554;
extern short g_004c6558;
extern int g_004c655c;
extern int g_004c6560;
extern int g_00545878;
extern int g_0054585c;
extern int g_00a2c0e4;
extern Snapshot g_00a2c100;
extern int g_00a2c170;
extern int g_00a365a0;
extern short g_00a371d4;
extern short g_00a371d6;
extern unsigned short g_00a68fc2;
extern int g_00a37d64;
extern int g_00a6adc0;
extern char g_0044f620[];
extern Entry4ae6f4 g_004ae6f4[];

extern void __fastcall fn_402520(void);
extern void __fastcall fn_405d70(void);
extern void __cdecl fn_4060a0(void);
extern void __fastcall fn_406150(void);
extern void __fastcall fn_408e40(void *self, int size);
extern void __fastcall fn_41b950(void);
extern void __fastcall fn_422cd0(void);
extern int __fastcall fn_432c50(Obj432c50 *p);
extern void __fastcall fn_4357c0(void);
extern void __fastcall fn_435860(void);
extern int __fastcall fn_435c70(int a, int b);
extern int __fastcall fn_436000(void);
extern int __fastcall fn_436a10(void);
extern void __fastcall fn_4421b0(void);
extern void __fastcall fn_44a250(int a, int b);
extern void __fastcall fn_44d7b0(void);
extern void __fastcall fn_44d7e0(void);
extern void __fastcall fn_44d830(void);
extern void __fastcall fn_44d840(void);
extern char __fastcall fn_451680(void);
extern void __fastcall fn_458300(void);
extern int __fastcall fn_458320(int arg);
extern int __fastcall fn_458480(char *arg);
extern int __fastcall fn_45a000(int value);

int __cdecl t_451700(void)
{
    g_00a6adc0 = fn_458320(0x801fff00);
    g_00a6adc0 = fn_458320(0x1f8003fc);
    g_004b5c58->state = 0;
    fn_44d840();
    fn_422cd0();
    fn_41b950();
    g_00a2c0e4 = 0x801ffd00 - g_00545878 - g_0054585c;
    fn_408e40((void *)(g_0054585c + g_00545878), g_00a2c0e4);
    fn_4357c0();
    fn_45a000(0);
    fn_402520();

    for (;;) {
    dispatch_state:
        if (g_004b5c58->state == 0xe0)
            break;
        if (g_004b5c58->state == 1) {
            fn_406150();
            fn_4060a0();
        }
        if (g_004b5c58->state == 0x80) {
            fn_405d70();
        }
        if (g_004b5c58->state == 2) {
            fn_406150();
            fn_4060a0();
        }
        if (g_004b5c58->state == 3) {
            fn_406150();
            fn_4060a0();
        }
        if (g_004b5c58->state == 0x40) {
            fn_406150();
            fn_4060a0();
        }
        if (g_004b5c58->state == 0x60) {
            fn_406150();
            fn_4060a0();
        }
        if (g_004b5c58->state == 4) {
            fn_406150();
            fn_4060a0();
        }
        if (g_004b5c58->state != 0xff)
            continue;

        fn_422cd0();
        g_004b5c58->state = 0;
        {
            unsigned int flags = g_004b5c58->flags;
            if (flags & 8) {
                short f63;
                g_00a2c170 = (int)flags;
                g_004b5c58->flags &= 0xff7fffff;
                g_004b5c58->flags |= 0x2000000;
                f63 = (short)g_004b5c58->f63;
                g_004c6558 = f63;
                g_00a371d4 = (short)g_004b5c58->f63;
                switch (f63) {
                case 1:
                    g_00a371d6 = 2;
                    break;
                case 7:
                    g_00a371d6 = 0;
                    break;
                }
            }
        }

        g_00a37d64 = 0;
        if (g_004b5c58->state != 0)
            goto dispatch_state;

        do {
            fn_4357c0();
            fn_4421b0();
            g_004b5c58->flags &= 0xffce35f8;
            g_004b5c58->flags |= 1;
            g_00a365a0 = 0;

            while (g_004b5c58->state == 0) {
                g_00a2c100 = *g_004b5c58;
                if (!(g_004b5c58->flags & 8) && g_004c655c != 6 && g_004c655c != 7) {
                    fn_458320(g_00a6adc0);
                    g_004c6558 = (short)fn_436a10();
                    g_00a6adc0 = fn_458320(0x1f8003fc);
                }
                fn_435860();
                if (g_004c6558 == -1) {
                    g_004c655c = 1;
                    goto handle_exit;
                }
                g_00a37d64 = g_004c6554;
                if ((g_00a371d6 >= 2 &&
                     fn_435c70((int)g_004ae6f4[(int)g_004c6558].b, (int)g_00a371d6) != 0) ||
                    (g_00a371d6 <= 1 &&
                     fn_435c70((int)g_004ae6f4[(int)g_004c6558].a, (int)g_00a371d6) != 0)) {
                    fn_458480(g_0044f620);
                    g_004c655c = 0;
                } else {
                    g_00a68fc2 = 0;
                    g_00a37d64 = (int)((unsigned int)(g_004c6554 * 1000 -
                                                      g_00a37d64 * 1000) / 60u);
                    fn_44a250(g_004c6560, 0);
                    fn_432c50((Obj432c50 *)g_004c6560);
                    fn_458320(g_00a6adc0);
                    g_004c655c = fn_436000();
                    g_00a6adc0 = fn_458320(0x1f8003fc);
                }
                fn_458300();
                fn_435860();
                if (g_004c655c == 3 || g_004c655c == 4) {
                    if (g_004b5c58->f62 & 1) {
                        if (fn_451680())
                            g_004b5c58->state = 2;
                    }
                    if (g_004c6558 == 15 && g_00a371d6 >= 2)
                        g_004b5c58->f64 &= 0xffff7fffu;
                    if (g_004c6558 == 15 && g_00a371d6 < 2)
                        g_004b5c58->state = 0x60;
                }
                if (g_004c655c == 6)
                    *g_004b5c58 = g_00a2c100;
                if (g_004c655c == 5 || (g_004b5c58->flags & 8)) {
                    g_004b5c58->flags = (unsigned int)g_00a2c170;
                    g_004b5c58->flags &= 0xfffffff7;
                    g_004b5c58->state = 0x80;
                }
                if (g_004c655c == 1 || g_004c655c == 2) {
                handle_exit:
                    if (g_004c655c == 2) {
                        if (g_004b5c58->flags & 8)
                            g_004b5c58->state = 0x80;
                        else
                            g_004b5c58->state = 0x40;
                    }
                    if (g_004c655c == 1)
                        g_004b5c58->state = 0x80;
                    fn_44d7e0();
                    fn_44d830();
                    fn_44d7b0();
                }
            }
        } while (g_004b5c58->state == 0);
    }
    return 0;
}
