/*
 * probes/r_423430/cand.c
 */

typedef struct Obj {
    short kind;          /* 0x00 */
    short pad02;         /* 0x02 */
    short flag;          /* 0x04 */
    short val6;          /* 0x06 */
    int pad08[2];        /* 0x08..0x0f */
    int gval;            /* 0x10 */
    short f14;           /* 0x14 */
    short f16;           /* 0x16 */
    short f18;           /* 0x18 */
    char pad1a[0x12];    /* 0x1a..0x2b */
    short f2c;           /* 0x2c */
    short f2e;           /* 0x2e */
    short f30;           /* 0x30 */
    char pad32[4];       /* 0x32..0x35 */
    short f36;           /* 0x36 */
    short f38;           /* 0x38 */
    short pad3a;         /* 0x3a */
    short f3c;           /* 0x3c */
    short f3e;           /* 0x3e */
    int f40;             /* 0x40 */
    int f44;             /* 0x44 */
} Obj; /* sizeof == 0x48 */

extern int g_00a319e4;
extern short g_00a31b70[];
extern int __fastcall fn_418dd0(void);

void __fastcall t_423430(short *a, Obj *o, int c, short d)
{
    int g = g_00a319e4;
    o->gval = g;
    if (g_00a319e4 != 0) {
        o->kind = 0x21;
        o->f14 = a[0];
        o->f16 = a[1];
        o->f18 = a[2];
        o->f44 = c;
        o->f2c = 0xc0;
        o->f40 = 0;
        o->f3c = 0;
        o->f38 = 0;
        o->f3e = 0;
        o->f2e = 0xc0;
        o->f30 = 0xc0;
        o->val6 = d;
        o->flag = (short)(fn_418dd0() & 1);
        o->f36 = g_00a31b70[o->f3e];
    }
}
