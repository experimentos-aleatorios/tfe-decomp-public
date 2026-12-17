/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401fb0 (984 B code / 992 B span, TU 0, GAME).
 * - Loads flag UI textures/palettes, initializes primitive buffers, then loops
 *   until the flag object reports a selection.  Returns the selected mode byte.
 * - MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 * - The three dense switches use separate case arms in binary block order so
 *   their duplicate jump-table targets are preserved.
 */
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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

typedef struct Obj454BF0 {
    unsigned char data[0x18];
    unsigned char b18;
    unsigned char b19;
    unsigned char b1a;
    unsigned char b1b;
    unsigned char rest[0x40];
} Obj454BF0;

extern unsigned int *g_004b5c58;

extern unsigned char g_00a705c0[];
extern unsigned char g_00a70655;
extern unsigned char g_00a70654;
extern unsigned char g_00a70660[];
extern unsigned char g_00a70674[];
extern unsigned char g_00a706a0[];
extern unsigned char g_00a706fc[];
extern unsigned char g_00a70760[];
extern unsigned char g_00a70860[];

extern short g_00a70668;
extern short g_00a7066a;
extern short g_00a7066e;
extern short g_00a7067c;
extern short g_00a7067e;
extern short g_00a70682;
extern unsigned char g_00a706b6;
extern unsigned char g_00a706b7;
extern unsigned char g_00a706b8;
extern unsigned char g_00a70712;
extern unsigned char g_00a70713;
extern unsigned char g_00a70714;

extern const char g_004ad078[];
extern const char g_004ad08c[];
extern const char g_004ad09c[];
extern const char g_004ad0b0[];
extern const char g_004ad0c4[];

extern int __fastcall fn_401570(void);
extern int __fastcall fn_4015c0(void);
extern void __fastcall fn_401730(const char *name, u16 b, u16 c);
extern void __fastcall fn_4017a0(void *p, unsigned int a, unsigned int b);
extern int __fastcall fn_4018b0(void *p);
extern void __fastcall fn_401910(u8 n, u8 mode);
extern void __fastcall fn_401e00(u8 n);
extern void __fastcall fn_4027b0(void *p, void *q, unsigned int idx);
extern void __fastcall fn_402880(int key, unsigned short arg2, unsigned short arg3);
extern R454b40 *__fastcall fn_454b40(R454b40 *self, unsigned short a1, unsigned short a2, unsigned int a3, unsigned int a4);
extern PrimRect *__fastcall fn_454b80(PrimRect *p, unsigned short x, unsigned short y, int w, int h);
extern void __fastcall fn_454bd0(void *p);
extern Obj454BF0 *__fastcall fn_454bf0(Obj454BF0 *src);
extern void __fastcall fn_454cc0(void *p, unsigned int n);
extern void __fastcall fn_456d70(u32 *p);
extern int __fastcall fn_457140(int a);
extern void __fastcall fn_458300(void);
extern int __fastcall fn_458310(int arg0, u8 arg1, int arg2, int arg3);
extern void __fastcall fn_458460(int value);
extern void *__fastcall fn_458470(void *p);
extern void __fastcall fn_458ac0(int a, int b);

u8 __fastcall t_401fb0(void)
{
    u8 dir;
    u8 angle;
    u8 mode;
    u8 shown;
    u32 last;
    short rect[4];
    unsigned char *src;
    u32 idx;
    u32 off;
    void *base;
    int key;
    u8 a;
    int pressed;

    mode = 1;
    last = 0;
    angle = 0x20;
    dir = 8;
    shown = 0;

    fn_402880((int)g_004ad0c4, 0x280, 0);
    fn_402880((int)g_004ad0b0, 0x300, 0);
    fn_402880((int)g_004ad09c, 0x340, 0);
    fn_401730(g_004ad08c, 0x280, 0x100);
    fn_401730(g_004ad078, 0x300, 0x100);
    fn_454cc0(g_00a70760, 0x40);
    fn_454cc0(g_00a70860, 0x40);

    rect[0] = 0;
    rect[1] = 0;
    rect[2] = 0x200;
    rect[3] = 0x200;
    fn_458310((int)rect, 0, 0, 0);

    fn_457140(0);
    fn_458470(0);
    fn_458460(0);

    fn_454b40((R454b40 *)g_00a70660, 0, 0, 0x140, 0xf0);
    fn_454b40((R454b40 *)g_00a70674, 0, 0xf0, 0x140, 0xf0);
    fn_454b80((PrimRect *)g_00a706fc, 0, 0, 0x140, 0xf0);
    fn_454b80((PrimRect *)g_00a706a0, 0, 0xf0, 0x140, 0xf0);

    src = (unsigned char *)g_004b5c58;
    g_00a70668 = (short)(signed char)src[4];
    g_00a7066a = (short)(signed char)src[5];
    g_00a7066e = 0xff;
    g_00a7067c = (short)(signed char)src[4];
    g_00a7067e = (short)(signed char)src[5];
    g_00a70682 = 0xff;

    g_00a706b8 = mode;
    g_00a70714 = mode;
    g_00a706b6 = mode;
    g_00a70712 = mode;
    g_00a706b7 = 0;
    g_00a70713 = 0;

    fn_454bd0(g_00a70660);
    fn_454bf0((Obj454BF0 *)g_00a706a0);
    fn_458300();
    fn_458ac0(0xa0, 0x78);
    fn_458460(1);
    fn_4017a0(g_00a705c0, 0x280, 0);

    for (;;) {
        if (shown) shown = 0; else shown = 1;
        idx = (u32)shown;
        off = idx << 8;
        base = g_00a70760 + off;
        fn_454cc0(base, 0x40);
        if (fn_4018b0(g_00a705c0) != 0) {
            break;
        }
        if (g_00a70654 != 0 || g_00a70655 != 0) {
            fn_4027b0(g_00a705c0, g_00a70760 + off + 0x3c, idx);
        }
        if (angle > 0x80 || angle < 8) {
            dir = (u8)(0 - dir);
        }
        angle = (u8)(angle + dir);
        fn_401910(shown, mode);
        fn_401e00(shown);

        key = fn_4015c0();
        if (key != (int)last) {
            last = (u32)key;
            if (key & 0x80) {
                switch ((u8)mode) {
                case 2: mode = 0; break;
                case 1: mode = 2; break;
                case 4: mode = 1; break;
                case 3: mode = 4; break;
                case 0: break;
                }
            }
            if (key & 0x10) {
                switch ((u8)mode) {
                case 1: mode = 0; break;
                case 3: mode = 1; break;
                case 4: mode = 1; break;
                case 0: break;
                case 2: break;
                }
            }
            if (key & 0x20) {
                switch ((u8)mode) {
                case 0: mode = 2; break;
                case 2: mode = 1; break;
                case 1: mode = 4; break;
                case 4: mode = 3; break;
                case 3: break;
                }
            }
            if (key & 0x40) {
                switch ((u8)mode) {
                case 0: mode = 1; break;
                case 1: mode = 4; break;
                case 2: mode = 1; break;
                }
            }
        }

        if ((u8)fn_401570() != 0) {
            if ((unsigned char)(g_00a70655 | g_00a70654) == 0) {
                g_00a70655 = 1;
            }
        }
        fn_457140(0);
        fn_458470(0);
        fn_454bd0(g_00a70660 + idx * 20);
        fn_454bf0((Obj454BF0 *)(g_00a706a0 + idx * 92));
        fn_456d70((u32 *)base);
    }

    fn_457140(0);
    return mode;
}
