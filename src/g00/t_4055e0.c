/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004055e0..0x00405d67 (1936 B span, TU 0, GAME region).
 * - Semantics: Main menu initialization and loop. Sets up graphics, loads MENU
 *   textures/palettes/VAGs, runs menu state machine dispatching on g_004c6334,
 *   handles timers/transitions, tears down and loads MENU\LOADING.TIM.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: fn_458320's fastcall ECX argument appears in the disassembly
 *   as a bare `mov ecx,N`; model it as a dummy int argument, including zero
 *   for calls that superficially look parameterless.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct DrawBufOT { unsigned char data[0x100]; } DrawBufOT;

typedef struct MenuItem {
    int flags;
    unsigned char pad04[0x0c - 0x04];
    unsigned short field0c;
    unsigned char pad0e[0x1c - 0x0e];
} MenuItem;

typedef struct BankEntry {
    unsigned char pad00[0x3c];
    MenuItem item[5];
} BankEntry;

typedef struct BankSlot {
    BankEntry *entries;
    unsigned char reserved[12];
} BankSlot;

typedef struct R454b40 {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short fa;
    unsigned short fc;
    unsigned short fe;
    unsigned char  f10;
    unsigned char  f11;
} R454b40;

typedef struct PrimRect {
    unsigned short x0;
    unsigned short y0;
    unsigned short w0;
    unsigned short h0;
    unsigned short pad08;
    unsigned short pad0A;
    unsigned short x1;
    unsigned short y1;
    unsigned short w1;
    unsigned short h1;
    unsigned short field14;
    unsigned char  field16;
    unsigned char  field17;
    unsigned char  field18;
    unsigned char  field19;
    unsigned char  field1A;
    unsigned char  field1B;
} PrimRect;

typedef struct Obj454BF0 { unsigned char pad0[0x1c]; } Obj454BF0;

typedef struct RectArg {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
} RectArg;


typedef struct MenuObj {
    unsigned char pad00[0x10];
    unsigned short f10;
    unsigned char pad12[0x3c - 0x12];
    int f3c;
    unsigned char pad40[0x48 - 0x40];
    unsigned short f48;
    unsigned char pad4a[0x58 - 0x4a];
} MenuObj;

typedef struct ConfigBlock {
    int f00;
    short f04;
    unsigned char f06;
    unsigned char pad07;
    short f08;
    short f0a;
    int f0c;
    unsigned char f10[4];
    unsigned char f14;
    unsigned char pad15[5];
    unsigned short f1a;
    unsigned char pad1c[0x3e - 0x1c];
    unsigned short f3e;
    unsigned short f40;
    unsigned short f42;
    unsigned short f44;
    unsigned short f46;
    unsigned short f48;
    unsigned char pad4a[0x60 - 0x4a];
    unsigned char f60;
    unsigned char pad61[2];
    unsigned char f63;
    unsigned char pad64[0x78 - 0x64];
    int f78;
    unsigned char pad7c[0xa0 - 0x7c];
    short fa0;
    unsigned char padA2[0x1a6 - 0xa2];
    unsigned short f1a6;
} ConfigBlock;

extern const char g_004ad4cc[];
extern const char g_004ad4e0[];
extern const char g_004ad4f4[];
extern const char g_004ad504[];
extern const char g_004ad518[];
extern const char g_004ad52c[];
extern const char g_004ad540[];
extern const char g_004ad554[];
extern const char g_004ad568[];
extern const char g_004ad57c[];
extern const char g_004ad590[];
extern const char g_004ad5a4[];
extern const char g_004ad5b8[];
extern const char g_004ad5cc[];

extern BankSlot g_004ae370[];
extern unsigned char g_004ad0f8;
extern unsigned char g_004ad0fc;
extern void *g_004c631c;
extern int g_004c6320;
extern int g_004c6324;
extern int g_004c6328;
extern int g_004c6330;
extern int g_004c6334;
extern int g_004c633c;
extern int g_004c6340;
extern int g_004c6344;
extern int g_004c6348;

extern MenuObj *g_004ae390;
extern MenuObj *g_004ae3a0;
extern MenuObj *g_004ae3b0;
extern MenuObj *g_004ae3d0;
extern R454b40 g_00a6a980;
extern R454b40 g_00a6a994;
extern unsigned char g_00a6aac0;
extern unsigned char g_00a6ab40[];
extern int g_00a6adc0;
extern PrimRect g_00a70140;
extern unsigned char g_00a701d5;
extern unsigned char g_00a701d4;
extern PrimRect g_00a701e0;
extern R454b40 g_00a7023c;
extern DrawBufOT g_00a702a0[];
extern unsigned char g_00a702f0[];

extern int g_0054585c;
extern int g_00545878;

extern void __fastcall fn_401000(void);
extern void __fastcall fn_4011a0(void);
extern void __fastcall fn_401270(int value);
extern void __fastcall fn_401280(void);
extern void __fastcall fn_4012c0(void);
extern void __fastcall fn_4012f0(unsigned short track, unsigned char mode);
extern void __fastcall fn_401400(void *obj);
extern void __fastcall fn_401500(void);
extern void __fastcall fn_401540(void);
extern int  __fastcall fn_4018b0(void *p);
extern int  __fastcall fn_402640(void);
extern void __fastcall fn_402670(void);
extern void __fastcall fn_4026a0(void);
extern void __fastcall fn_4026b0(void *obj, int a2, int a3);
extern void __fastcall fn_4027b0(void *obj, void *src, int a3);
extern void __fastcall fn_402880(const char *key, unsigned short arg2, unsigned short arg3);
extern void __fastcall fn_4028d0(const char *name, short arg2, short arg3);
extern void __fastcall fn_402920(void);
extern void __fastcall fn_4029b0(void);
extern void __fastcall fn_4029c0(void);
extern void __fastcall fn_403800(void);
extern void __fastcall fn_403a90(void);
extern void __fastcall fn_403b90(void);
extern void __fastcall fn_403bf0(void);
extern void __fastcall fn_403d70(int a1, int a2);
extern void __fastcall fn_405170(void);
extern void __fastcall fn_4051e0(void);
extern void __fastcall fn_405270(void);
extern void __fastcall fn_405540(void);
extern int  __fastcall fn_406340(const char *name);
extern void __fastcall fn_406400(int arg);
extern void __fastcall fn_406450(int arg);
extern void __fastcall fn_406540(int x);
extern void __fastcall fn_406580(int obj, int val);
extern void __fastcall fn_408e40(void *self, int gap);
extern void __fastcall fn_408fa0(void *obj);
extern void __fastcall fn_41af90(void);
extern void __fastcall fn_41b0e0(void);
extern char __fastcall fn_41b210(int arg);
extern R454b40 *__fastcall fn_454b40(R454b40 *self, unsigned short a1, unsigned short a2, unsigned int a3, unsigned int a4);
extern PrimRect *__fastcall fn_454b80(PrimRect *p, unsigned short x, unsigned short y, int w, int h);
extern void __fastcall fn_454bd0(void *p);
extern Obj454BF0 *__fastcall fn_454bf0(Obj454BF0 *src);
extern void __fastcall fn_454cc0(void *p, int a2);
extern void __fastcall fn_457140(int arg);
extern int __fastcall fn_4582e0(int key);
extern void __fastcall fn_458300(void);

extern int  __fastcall fn_458310(RectArg *rc, unsigned char a2, int a3, int a4);
extern int  __fastcall fn_458320(int arg);
extern int  __fastcall fn_458340(void);
extern void __fastcall fn_458460(int value);
extern int  __fastcall fn_458480(int arg);
extern void __fastcall fn_458ac0(int a1, int a2);

void __fastcall t_4055e0(void)
{
    RectArg rc;
    unsigned char *p;
    unsigned char mask;
    int i;
    int j;
    int state;
    unsigned char tmp;
    int v;
    extern ConfigBlock *g_004b5c58;

    ((int (__fastcall *)(void))fn_458320)();
    fn_458320(3);
    ((int (__fastcall *)(void))fn_458320)();
    fn_401500();
    fn_401280();
    fn_41af90();
    fn_402670();
    fn_458480((int)fn_4029b0);

    {
        int a = g_00545878;
        int b = g_0054585c;
        int gap = 0x801ffd00 - a;
        gap -= b;
        b += a;
        fn_408e40((void *)b, gap);
        (void)gap;
    }

    fn_454b80(&g_00a701e0, 0, 0, 0x400, 0x200);
    fn_454bf0((Obj454BF0 *)&g_00a701e0);

    rc.f0 = 0x200;
    rc.f2 = 0;
    rc.f4 = 0x200;
    rc.f6 = 0x200;
    fn_458310(&rc, 0, 0, 0);

    fn_457140(0);
    fn_458460(1);
    fn_458320(1);

    fn_454b80(&g_00a701e0, 0, 0, 0x140, 0x100);
    fn_454b80((PrimRect *)&g_00a7023c, 0, 0x100, 0x140, 0x100);
    fn_454b40(&g_00a6a980, 0, 0x100, 0x140, 0x100);
    g_00a6a980.fe = 0x100;
    fn_454b40(&g_00a6a994, 0, 0, 0x140, 0x100);
    g_00a6a994.fe = 0x100;
    fn_458300();
    fn_458ac0(0xa0, 0x80);

    p = (unsigned char *)g_004b5c58;
    g_00a6a980.f8 = (unsigned short)(short)(signed char)p[4];
    g_00a6a980.fa = (unsigned short)(short)(signed char)p[5];
    g_00a6a994.f8 = (unsigned short)(short)(signed char)p[4];
    g_00a6a994.fa = (unsigned short)(short)(signed char)p[5];
    fn_454bf0((Obj454BF0 *)&g_00a701e0);
    fn_454cc0(&g_00a702a0[0], 0x40);
    fn_454cc0(&g_00a702a0[1], 0x40);

    rc.f0 = 0;
    rc.f2 = 0;
    rc.f4 = 0x200;
    rc.f6 = 0x200;
    fn_458310(&rc, 0, 0, 0);
    fn_457140(0);
    fn_454bd0(&g_00a6a980);

    fn_402880(g_004ad5cc, 0x200, 0);
    fn_402880(g_004ad5b8, 0x240, 0);
    fn_4028d0(g_004ad5a4, 0x200, 0x100);
    fn_402880(g_004ad590, 0x280, 0);
    fn_402880(g_004ad57c, 0x2c0, 0);
    fn_4028d0(g_004ad568, 0x200, 0x101);
    fn_402880(g_004ad554, 0x300, 0);
    fn_402880(g_004ad540, 0x340, 0);
    fn_4028d0(g_004ad52c, 0x200, 0x102);
    fn_402880(g_004ad518, 0x380, 0);
    fn_4028d0(g_004ad504, 0x200, 0x103);

    fn_405540();
    g_004c6344 = fn_406340(g_004ad4f4);
    g_004c6348 = fn_406340(g_004ad4e0);
    fn_406580((int)g_004c6344, (int)g_004b5c58->f0a * 0x80 - 1);
    fn_406580((int)g_004c6348, (int)g_004b5c58->f0a * 0x80 - 1);
    fn_401000();
    fn_403bf0();
    fn_4026b0(&g_00a70140, 0x200, 0);
    fn_4012f0(9, 2);

    g_004ad0f8 = 0x80;
    g_004ad0fc = 4;
    g_004c6320 = 0;
    g_004c6324 = 0;
    g_004c6328 = 0;
    fn_401270(0);

    g_004c6340 = g_004c633c;
    fn_405270();
    i = 0xd;
    for (;;) {
        v = fn_402640() & ~0x4000;
        g_004c6320 = v;
        if (fn_4582e0(0x1b))
            g_004c6320 |= 0x1000;
        if (fn_4582e0(i))
            g_004c6320 |= 0x4000;

        if ((g_00a701d4 | (unsigned char)g_00a701d5) == 0) {
            if (g_004c6320 != 0 || g_004c6334 != i)
                g_004c6340 = g_004c633c;
            fn_403d70(g_004c6320, g_004c6324);
        } else {
            fn_401400(&g_00a70140);
        }

        if (g_004c6334 == 2) {
            if (g_004ae390->f10 != 0) {
                g_004ae390->f10--;
            } else {
                g_004ae390->f10 = 0;
                fn_405170();
            }
        }
        if (g_004c6334 == 3) {
            if (g_004ae3a0->f10 != 0) {
                g_004ae3a0->f10--;
            } else {
                g_004ae3a0->f10 = 0;
                fn_4051e0();
            }
        }
        if (g_004c6334 == 6) {
            if (g_004ae3d0->f10 != 0) {
                g_004ae3d0->f10--;
            } else {
                mask = g_00a6aac0;
                g_004ae3d0->f10 = 0;
                g_004c6334 = 7;
                state = 0;
                do {
                    if (mask & 1) {
                        g_004ae370[g_004c6334].entries->item[state].flags |= 1;
                        g_004ae370[g_004c6334].entries->item[state].flags |= 2;
                        g_004ae370[g_004c6334].entries->item[state].field0c = g_00a6ab40[state * 0x80];
                    } else {
                        g_004ae370[g_004c6334].entries->item[state].flags &= ~1;
                        g_004ae370[g_004c6334].entries->item[state].flags &= ~2;
                    }
                    mask >>= 1;
                    state++;
                } while (state < 5);
                fn_403b90();
                fn_403a90();
                i = 0xd;
            }
        }
        if (g_004c6334 == 7) {
            if (g_00a701d5 == 0 && fn_41b210(0) != 1) {
                g_004c6334 = 4;
                fn_403a90();
                fn_403b90();
                fn_406450(g_004c6348);
            }
        }
        if (g_004c6334 == 4) {
            if (g_004ae3b0->f10 != 0) {
                g_004ae3b0->f10--;
            } else {
                g_004ae3b0->f10 = 0x78;
                g_004c6334 = i;
                fn_403a90();
                fn_403b90();
                fn_406450(g_004c6348);
            }
        }
        if (g_004c6334 == 0xa)
            fn_403800();

        if (g_004c633c - g_004c6340 > 0x5dc) {
            for (j = 0x18; j < 0x5e; j += 2)
                *(unsigned short *)((char *)g_004b5c58 + j) = 0;
            g_004b5c58->f06 = 1;
            g_004b5c58->f1a = 0;
            g_004b5c58->f42 = 0;
            g_004b5c58->f44 = 0;
            g_004b5c58->f46 = 0;
            g_004b5c58->f48 = 0;
            g_004b5c58->f14 = 0;
            g_00a701d5 = 1;
            g_004c6340 = g_004c633c;
            tmp = g_004b5c58->f63;
            if (tmp != 0xff) {
                if (tmp == 7) {
                    g_004b5c58->f00 |= 8;
                    g_004b5c58->f63 = 0xff;
                    g_004b5c58->f60 = 1;
                }
            } else {
                g_004b5c58->f00 |= 8;
                g_004b5c58->f63 = 7;
                g_004b5c58->f60 = 0xff;
            }
        }

        fn_4029c0();
        fn_4011a0();
        if (!fn_4018b0(&g_00a70140)) {
            if (g_00a701d4 != 0 || g_00a701d5 != 0)
                fn_4027b0(&g_00a70140, (unsigned char *)&g_00a702f0 + (g_004c6330 << 8), g_004c6330);
            fn_402920();
            continue;
        }
        break;
    }

    fn_457140(0);
    fn_458480(0);
    fn_4026a0();
    fn_41b0e0();
    fn_4012c0();
    fn_406540(g_004c6348);
    fn_406540(g_004c6344);
    fn_401540();

    fn_454b80(&g_00a701e0, 0, 0, 0x400, 0x200);
    fn_454bf0((Obj454BF0 *)&g_00a701e0);
    rc.f0 = 0;
    rc.f2 = 0;
    rc.f4 = 0x400;
    rc.f6 = 0x200;
    fn_458310(&rc, 0, 0, 0);
    fn_457140(0);
    fn_454b40(&g_00a6a980, 0, 0, 0x140, 0x100);
    g_00a6a980.fe = 0x100;
    {
        unsigned char *cfg = (unsigned char *)g_004b5c58;
        g_00a6a980.f8 = (unsigned short)(short)(signed char)cfg[4];
        g_00a6a980.fa = (unsigned short)(short)(signed char)cfg[5];
    }
    fn_454bd0(&g_00a6a980);
    fn_406400(g_004c6348);
    fn_406400(g_004c6344);
    fn_408fa0(g_004c631c);
    ((void (__fastcall *)(const char *))fn_458300)(g_004ad4cc);
    fn_458320(3);
    ((int (__fastcall *)(void))fn_458320)();
    fn_458340();
}
