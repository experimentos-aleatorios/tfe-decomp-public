/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00428590..0x00428a00 (1136 B code / 1136 B span), TU 13 (g13).
 * MSVC 5.0 SP3 /nologo /Gr /O2 /c
 *
 * __fastcall, self in ECX, FPO frame 0x88.
 * Stack order: next(0x10), vtx[4](0x14), buf1(0x34), buf2(0x40),
 *              packed(0x4c), aim(0x50..0x87).
 * Callees: fn_422d50, fn_40d010, fn_40cff0, fn_418dd0, fn_41ae90,
 *          fn_427a40 (same TU), fn_424b60, fn_425880.
 */

typedef struct Pair { short x; short y; } Pair;

typedef struct Corner { short z; short x; short y; short pad; } Corner;

typedef struct Rot {
    char  pad0[0x14];
    Pair  a;             /* 0x14 */
    Pair  b;             /* 0x18 */
    short c;             /* 0x1c */
    short d;             /* 0x1e */
    short e;             /* 0x20 */
    char  pad22[0x26];
} Rot;

typedef struct WorldObj {
    short f00;           /* 0x00 */
    short f02;           /* 0x02 */
    short f04;           /* 0x04 */
    short f06;           /* 0x06 */
    void *ctx;           /* 0x08 */
    char  pad0c[0x08];
    Pair  f14;           /* 0x14 */
    Pair  f18;           /* 0x18 */
    char  pad1c[0x0e];
    short f2a;           /* 0x2a */
    char  pad2c[0x0c];
    short f38;           /* 0x38 */
    short f3a;           /* 0x3a */
    short f3c;           /* 0x3c */
    short f3e;           /* 0x3e */
    int   f40;           /* 0x40 */
    int   f44;           /* 0x44 */
} WorldObj;

typedef struct Ctx {
    char  pad00[0x20];
    int   f20;           /* 0x20 */
    char  pad24[0x1dc];
    int   f200;          /* 0x200 */
    int   f204;          /* 0x204 */
    int   f208;          /* 0x208 */
    char  pad20c[0x38];
    void *f244;          /* 0x244 */
    char  pad248[0xab];
    unsigned char f2f3; /* 0x2f3 */
} Ctx;

typedef struct Spawn {
    short f00;
    short f02;
    short f04;
    char  pad06[0x34];
    short f3a;
} Spawn;

extern void __fastcall fn_422d50(Rot *p);
extern short __fastcall fn_40d010(int a);
extern short __fastcall fn_40cff0(int a);
extern int __fastcall fn_418dd0(void);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_427a40(void *ctx244, int edxParam, int a, int b, void *c);
extern Spawn *__fastcall fn_424b60(void *obj, int type, int a, int b);
extern void __fastcall fn_425880(Corner *a1, Corner *a2, Corner *a3, Corner *a4,
                                 unsigned int a5, unsigned int a6, unsigned int a7,
                                 int a8, int a9, void *a10);

extern unsigned short g_00a365de;
extern unsigned short g_00a365e2;
extern unsigned short g_00a365fa;
extern unsigned short g_00a36606;
extern unsigned int g_00a36610;
extern short g_00a5c660;
extern short g_00a5c664;
extern short g_00a5c66a;

void __fastcall t_428590(WorldObj *self)
{
    Ctx *ctx = (Ctx *)self->ctx;
    int next;
    Corner vtx[4];
    unsigned char buf1[12];
    unsigned char buf2[12];
    int packed;
    Rot aim;
    int end, start, scale, offset, col, sval, ang, colorA, colorB;

    if (ctx->f244 == 0 || ctx->f20 == 0) {
        self->f00 = 0;
        return;
    }

    self->f14.x = (short)(-ctx->f200 >> 8);
    self->f14.y = (short)(ctx->f204 >> 4);
    self->f18.x = (short)(ctx->f208 >> 8);
    fn_422d50((Rot *)self);

    buf1[4] = 0xc0;
    buf1[10] = 0xdf;
    buf1[5] = 0xe0;
    buf1[11] = 0xe0;
    buf1[0] = 0xc0;
    buf1[1] = 0xe7;
    buf1[8] = 0xdf;
    buf1[9] = 0xe7;
    *(unsigned short *)(buf1 + 6) = (unsigned short)((g_00a365de - 1) | 0x20);
    *(unsigned short *)(buf1 + 2) = g_00a36606;
    buf2[4] = 0x80;
    buf2[10] = 0x9f;
    buf2[5] = 0x20;
    buf2[11] = 0x20;
    buf2[0] = 0x80;
    buf2[1] = 0x3f;
    buf2[8] = 0x9f;
    buf2[9] = 0x3f;
    *(unsigned short *)(buf2 + 6) = (unsigned short)((g_00a365de - 1) | 0x20);
    *(unsigned short *)(buf2 + 2) = g_00a365fa;
    end = self->f40;
    start = self->f44;
    self->f40 = end + 0x4b0;
    scale = fn_40d010(self->f3e);
    self->f3e += 0x100;
    scale = scale * 100 >> 14;

    if (start < end) {
        col = (scale << 8) | scale;
        col = (col << 8) | scale;
        packed = col;
        next = start + 0x71c;
        while (start < end) {
            fn_427a40(ctx->f244, next, start, packed, buf1);
            start += 0x71c;
            next += 0x71c;
        }
    }

    offset = fn_418dd0();
    offset = (((offset & 3) + 4) << 16) / 360;
    {
        int q = 100 - (fn_418dd0() & 0x1f);
        int color = (q << 8) | q;
        color = (color << 8) | q;
        fn_427a40(ctx->f244, end + offset, end - offset, color, buf2);
    }

    if (self->f40 >= 0x8000)
        self->f00 = 0;
    else if (self->f40 >= 0x4000)
        self->f44 += 0x960;

    if (self->f3c == 0) {
        int i;
        for (i = 0; i < 6; i++) {
            Spawn *obj = fn_424b60(0, 0x12, 0, ((Ctx *)self->ctx)->f2f3);
            if (obj != 0) {
                obj->f3a = self->f2a + 1;
                obj->f04 = i & 1;
            }
        }
        self->f3c = (short)((fn_418dd0() & 7) + 1);
    }

    aim.a = self->f14;
    aim.b = self->f18;
    self->f3c--;
    ang = (fn_41ae90(aim.a.x + g_00a5c660, -(aim.b.x + g_00a5c664)) + 0x400) << 4;
    aim.a.x += (short)((fn_40cff0(ang) << 5) >> 14);
    aim.a.y -= 0x12;
    aim.b.x += (short)((fn_40d010(ang) << 5) >> 14);
    aim.d = -g_00a5c66a;
    aim.c = 0;
    aim.e = self->f06;
    self->f06 += 0x2f;

    self->f38 = self->f38 / 11 + self->f38 + 0x26;
    if (self->f38 > 0x85)
        self->f38 = 0;
    sval = 0x80 - ((self->f38 << 7) / 133);
    fn_422d50(&aim);

    vtx[2].y = 0;
    vtx[1].x = vtx[0].x = -self->f38;
    vtx[1].z = vtx[3].z = -self->f38;
    vtx[3].y = 0;
    vtx[0].z = vtx[2].z = vtx[3].x = vtx[2].x = self->f38;
    vtx[1].y = vtx[0].y = 0;

    colorB = (unsigned short)g_00a36610;
    colorA = (unsigned int)g_00a365e2 + 0xffffu;
    fn_425880(&vtx[1], &vtx[0], &vtx[3], &vtx[2],
              ((sval << 8) | sval) << 8 | sval,
              (colorB << 16) | 0x40c0,
              (colorA << 16) | 0x2040ff,
              0x7fc0, 0x7fff, ctx->f244);

    vtx[2].y = 0;
    vtx[0].x = -28;
    vtx[1].x = -28;
    vtx[3].z = -28;
    vtx[1].z = -28;
    vtx[3].y = 0;
    vtx[2].x = 28;
    vtx[3].x = 28;
    vtx[2].z = 28;
    vtx[0].z = 28;
    vtx[0].y = 0;
    vtx[1].y = 0;

    colorB = (unsigned short)g_00a36610;
    colorA = (unsigned int)g_00a365e2 + 0xffffu;
    fn_425880(&vtx[1], &vtx[0], &vtx[3], &vtx[2], 0x808080,
              (colorB << 16) | 0x40c0,
              (colorA << 16) | 0x2040ff,
              0x7fc0, 0x7fff, ctx->f244);
}
