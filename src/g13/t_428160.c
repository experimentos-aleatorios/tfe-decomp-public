#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
 * src/g13/t_428160.c -- Clean C reconstruction of 0x00428160 (587 B code / 592 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00428160..0x004283b0 (GAME, TU 13).
 * - Semantics: Updates a WorldObj particle/projectile:
 *   1) If p->owner (+0x08) is non-null, sets owner->field_30a=0x42, field_30b=0x7f when
 *      owner->field_2f2 <= 3, and resolves linked = &g_00a366ac[p->f3c], val = linked->f40.
 *   2) Calls fn_425830(p->f10->f04->f38, 0x20, 0x40, 0x1f, 0x1f, 0).
 *   3) Sets f1c=0, f1e=0x400-g_00a5c66a, f20=0xc00-p->f40, calls fn_425720(p, g_00a2d7ec, p->f44, 0).
 *   4) If p->f38 != 0 && owner != 0, calls fn_44dca0(owner, 0, p, p->f2c >> 4).
 *   5) Decrements p->f3e; when 0, clears p->code, decrements linked->f3c, and when 0 clears
 *      linked->code, clears owner->field_24c bit 0x400000 and calls fn_42e5f0(owner, g_00a37cd0).
 *   6) If val != 0, decrements linked->f40 if linked != 0. Otherwise updates velocity/color when
 *      p->f3e < 1 (or f2c/f2e/f30 when >= 1), steps f14/f16/f18 by f24/f26/f28 while recording
 *      old/new positions in g_00a2d880..g_00a2d898, and reverts on fn_441530(8) != 0.
 * - Compiler: MSVC 5.0 SP3 CL.EXE 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 592/592 B (587 B code), 0 diff, 18 relocs (matched d=121->0 via std4 headers).
 * - Lawcheck: CLEAN (--strict-code).
 */

typedef struct SubObj2 {
    unsigned char pad0[0x38];
    int f38;                    /* 0x38 */
} SubObj2;

typedef struct SubObj1 {
    unsigned char pad0[0x04];
    SubObj2 *f04;               /* 0x04 */
} SubObj1;

typedef struct Node {
    unsigned char pad0[0x18];
    struct Node *next;          /* 0x18 */
    unsigned char pad1[0x24c - 0x1c];
    unsigned int field_24c;     /* 0x24c */
    unsigned int flags;         /* 0x250 */
    unsigned char pad2[0x294 - 0x254];
    unsigned int field_294;     /* 0x294 */
    unsigned char pad3[0x2e8 - 0x298];
    unsigned short field_2e8;   /* 0x2e8 */
    unsigned char pad4[0x2f2 - 0x2ea];
    unsigned char field_2f2;    /* 0x2f2 */
    unsigned char pad5[0x305 - 0x2f3];
    unsigned char field_305;    /* 0x305 */
    unsigned char pad6[0x309 - 0x306];
    unsigned char field_309;    /* 0x309 */
    unsigned char field_30a;    /* 0x30a */
    unsigned char field_30b;    /* 0x30b */
} Node;

typedef struct WorldObj {
    short code;                 /* 0x00 */
    short pad02;                /* 0x02 */
    short x;                    /* 0x04 */
    short y;                    /* 0x06 */
    Node *owner;                /* 0x08 */
    unsigned char pad0c[0x04];
    SubObj1 *f10;               /* 0x10 */
    short f14;                  /* 0x14 */
    short f16;                  /* 0x16 */
    short f18;                  /* 0x18 */
    short link;                 /* 0x1a */
    short f1c;                  /* 0x1c */
    short f1e;                  /* 0x1e */
    short f20;                  /* 0x20 */
    short pad22;                /* 0x22 */
    short f24;                  /* 0x24 */
    short f26;                  /* 0x26 */
    short f28;                  /* 0x28 */
    short pad2a;                /* 0x2a */
    short f2c;                  /* 0x2c */
    short f2e;                  /* 0x2e */
    short f30;                  /* 0x30 */
    unsigned char pad32[0x06];
    short f38;                  /* 0x38 */
    short pad3a;                /* 0x3a */
    short f3c;                  /* 0x3c */
    short f3e;                  /* 0x3e */
    int f40;                    /* 0x40 */
    int f44;                    /* 0x44 */
} WorldObj; /* sizeof == 0x48 */

extern int g_00a2d7ec;
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern WorldObj *g_00a366ac;
extern short g_00a37cd0;
extern short g_00a5c66a;

extern void __fastcall fn_425720(WorldObj *p, int x, int y, int z);
extern void __fastcall fn_425830(int a, int b, int c, int d, int e, int f);
extern void __fastcall fn_42e5f0(Node *owner, int idx);
extern int __fastcall fn_441530(int a);
extern void __fastcall fn_44dca0(Node *owner, int zero, WorldObj *p, short param);

void __fastcall t_428160(WorldObj *p)
{
    Node *owner;
    WorldObj *linked;
    int val;

    owner = p->owner;
    if (owner != 0) {
        if (owner->field_2f2 <= 3) {
            owner->field_30a = 0x42;
            owner->field_30b = 0x7f;
        }
        linked = &g_00a366ac[p->f3c];
        val = linked->f40;
    } else {
        linked = 0;
        val = 0;
    }

    fn_425830(p->f10->f04->f38, 0x20, 0x40, 0x1f, 0x1f, 0);

    p->f1c = 0;
    p->f1e = (short)(0x400 - g_00a5c66a);
    p->f20 = (short)(0xc00 - p->f40);
    fn_425720(p, g_00a2d7ec, p->f44, 0);

    if (p->f38 != 0 && owner != 0) {
        fn_44dca0(owner, 0, p, p->f2c >> 4);
    }

    p->f3e--;
    if (p->f3e == 0) {
        p->code = 0;
        if (linked != 0) {
            linked->f3c--;
            if (linked->f3c == 0) {
                linked->code = 0;
                if (owner != 0) {
                    owner->field_24c &= ~0x400000;
                    fn_42e5f0(owner, g_00a37cd0);
                }
            }
        }
    }

    if (val == 0) {
        if (p->f3e < 1) {
            int k = p->f3e;
            unsigned int c;
            int r, g, b;
            k = -k;
            p->f28 = (short)((k * p->f28) / 20);
            p->f24 = (short)((k * p->f24) / 20);
            c = (unsigned int)p->f44;
            r = (c & 0xff) - 4;
            g = ((c >> 8) & 0xff) - 4;
            b = ((c >> 16) & 0xff) - 4;
            if (r < 0) r = 0;
            if (g < 0) g = 0;
            if (b < 0) b = 0;
            p->f44 = (((b << 8) | g) << 8) | r;
        } else if (p->f40 != 0) {
            p->f2c += 0x42;
            p->f2e = p->f2c;
            p->f30 = p->f2c;
        } else {
            p->f30 += 0x64;
            p->f2e += 0x64;
            p->f2c += 0x64;
        }

        g_00a2d880 = p->f14;
        g_00a2d884 = p->f16;
        g_00a2d888 = p->f18;
        p->f14 += p->f24;
        p->f16 += p->f26;
        p->f18 += p->f28;
        g_00a2d890 = p->f14;
        g_00a2d894 = p->f16;
        g_00a2d898 = p->f18;

        if (fn_441530(8) != 0) {
            p->f14 = (short)g_00a2d880;
            p->f16 = (short)g_00a2d884;
            p->f18 = (short)g_00a2d888;
        }
    } else if (linked != 0) {
        linked->f40--;
    }
}
