/*
 * src/GAME/t_424860.c -- Clean C reconstruction of 0x00424860 (141 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00424860..0x004248f0 (TU 12, GAME).
 * - Semantics: If global g_00a319bc is nonzero, initializes an Obj from an In record:
 *   sets type=0x2c, copies three words, derives a randomized value in [0x80,0xbf] via
 *   fn_418dd0() and stores it to fields 0x2c/0x2e/0x30, then configures either a
 *   "flag" variant (field_40=7, 0x1b8/0x1518) or default variant (field_40=9,
 *   0x8c/0xd3e); both set field_44=0x32ff. If g_00a319bc is zero, returns without
 *   further writes (beyond field_10).
 * - Inputs: __fastcall (In *in=ecx, Obj *obj=edx, int unused=stack+0, int flag=stack+4).
 * - Globals: g_00a319bc (int). Callee: fn_418dd0 (int __fastcall, no args used).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct In {
    unsigned short a; /* 0x00 */
    unsigned short b; /* 0x02 */
    unsigned short c; /* 0x04 */
} In;

typedef struct Obj {
    unsigned short type;       /* 0x00 */
    unsigned short pad_02;     /* 0x02 */
    unsigned short field_04;    /* 0x04 */
    unsigned short field_06;    /* 0x06 */
    unsigned char  pad_08[8];  /* 0x08-0x0f */
    int            field_10;   /* 0x10 */
    unsigned short field_14;   /* 0x14 */
    unsigned short field_16;   /* 0x16 */
    unsigned short field_18;   /* 0x18 */
    unsigned char  pad_1a[18]; /* 0x1a-0x2b */
    unsigned short field_2c;    /* 0x2c */
    unsigned short field_2e;    /* 0x2e */
    unsigned short field_30;    /* 0x30 */
    unsigned char  pad_32[14]; /* 0x32-0x3f */
    int            field_40;    /* 0x40 */
    int            field_44;    /* 0x44 */
} Obj; /* sizeof == 0x48 */

extern int g_00a319bc;
extern int __fastcall fn_418dd0(void);

void __fastcall t_424860(In *in, Obj *obj, int unused, int flag)
{
    obj->field_10 = g_00a319bc;
    if (g_00a319bc == 0) {
        return;
    }
    obj->type = 0x2c;
    obj->field_14 = in->a;
    obj->field_16 = in->b;
    obj->field_18 = in->c;
    {
        int v = fn_418dd0();
        v = (v & 0x3f) + 0x80;
        obj->field_30 = (unsigned short)v;
        obj->field_2e = (unsigned short)v;
        obj->field_2c = (unsigned short)v;
    }
    if (flag != 0) {
        obj->field_40 = 7;
        obj->field_04 = 0x1b8;
        obj->field_06 = 0x1518;
        obj->field_44 = 0x32ff;
    } else {
        obj->field_40 = 9;
        obj->field_04 = 0x8c;
        obj->field_06 = 0xd3e;
        obj->field_44 = 0x32ff;
    }
}
