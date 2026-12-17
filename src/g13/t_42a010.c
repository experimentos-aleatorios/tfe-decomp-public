/*
 * PORT NOTES -- PC.EXE 0x0042a010 (465 B code / 480 B span), TU 13 (GAME)
 *
 * Quad/sprite setup, __fastcall, object in ecx, FPO frame 0x70.
 * Stack order: v(0x10), r(0x14), c0..c3(0x18..0x37), p(0x38..),
 * offsets relative to esp after the 4 callee-saved pushes.
 */

typedef struct Pair { short x; short y; } Pair;

typedef struct Corner { short z; short x; short y; short pad; } Corner;

typedef struct WorldObj {
    short code;          /* 0x00 */
    short pad02;         /* 0x02 */
    short f04;           /* 0x04 */
    short f06;           /* 0x06 */
    char  pad08[0x0c];   /* 0x08 */
    Pair  f14;           /* 0x14 */
    Pair  f18;           /* 0x18 */
    char  pad1c[0x10];   /* 0x1c */
    short f2c;           /* 0x2c */
    short f2e;           /* 0x2e */
    short f30;           /* 0x30 */
    char  pad32[6];      /* 0x32 */
    short f38;           /* 0x38 */
    short f3a;           /* 0x3a */
    short f3c;           /* 0x3c */
    short f3e;           /* 0x3e */
    int   f40;           /* 0x40 */
} WorldObj;

typedef struct Rot {
    char  pad0[0x14];
    Pair  a;             /* 0x14 */
    Pair  b;             /* 0x18 */
    short c;             /* 0x1c */
    short d;             /* 0x1e */
    short e;             /* 0x20 */
    char  pad22[0x26];
} Rot;

extern int g_00a2d814;
extern unsigned short g_00a365de;
extern unsigned short g_00a36602;
extern int g_00a5c668;
extern short g_00a5c66a;

extern short __fastcall fn_40cff0(int a);
extern short __fastcall fn_40d010(int a);
extern void __fastcall fn_422d50(Rot *p);
extern void __fastcall fn_425880(Corner *a1, Corner *a2, Corner *a3,
                                 Corner *a4, unsigned int mat, unsigned int col2, unsigned int col1,
                                 int a8, int a9, int a10);

void __fastcall t_42a010(WorldObj *o)
{
    int v;
    int r;
    Corner c0;
    Corner c1;
    Corner c2;
    Corner c3;
    Rot p;
    short s;
    int ang;
    int mat;
    int k;
    int q;

    if (o->f3e == 0) {
        o->code = 0;
        return;
    }
    o->f3e = o->f3e - 1;
    o->f06 = o->f06 + o->f06 / o->f3a + o->f38;

    v = o->f06;
    r = o->f40 * v / o->f3c;

    c0.z = 0;
    c1.z = 0;
    c2.z = 0;
    c3.z = 0;
    c2.x = -r;
    c3.x = -r;
    c1.y = -r;
    c3.y = -r;

    ang = 0x4000 - ((int)o->f3e << 14) / o->f04;

    c0.x = r;
    c1.x = r;
    c0.y = r;
    c2.y = r;

    s = fn_40cff0(ang);
    mat = (((o->f2e * s) & 0x3fc000) | ((o->f2c * s) >> 8)) >> 6
        | (((o->f30 * s) & 0x3fc000) << 2);

    for (k = 0; k < 0x1000; k += 0x200) {
        p.a = o->f14;
        p.b = o->f18;
        p.a.y += -20 - r;
        p.d = 0x400 - g_00a5c66a;
        p.c = 0;
        p.e = 0x1000 - g_00a5c668;

        q = k << 4;
        s = fn_40cff0(q);
        p.a.x += (s * v) >> 14;
        s = fn_40d010(q);
        p.b.x += (s * v) >> 14;

        fn_422d50(&p);
        fn_425880(&c3, &c2, &c1, &c0, mat,
                  ((unsigned int)g_00a36602 << 16) | 0x80c0,
                  (((unsigned int)g_00a365de + 0xffffu) << 16) | 0x6080ff,
                  0xbfc0, 0xbfff, g_00a2d814);
    }
}
