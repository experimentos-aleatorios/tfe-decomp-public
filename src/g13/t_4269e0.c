/*
 * probes/r_4269e0/cand.c -- Clean C reconstruction of 0x004269e0 (90 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004269e0 (TU 13, GAME).
 * - Semantics: updates object timer/color fields and calls fn_425720; clamps
 *   state to 0 when field_04 becomes non-positive.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a2d814;
extern void __fastcall fn_425720(void *obj, int a2, int color, int flag);

struct Obj {
    short field_00;
    short pad02;
    short field_04;
    char pad06[0x16];
    short field_1c;
    short field_1e;
    short field_20;
    char pad22[0x1a];
    short field_3c;
};

void __fastcall t_4269e0(struct Obj *obj)
{
    int val;
    int color;
    int tmp;

    tmp = 0x400;
    val = obj->field_04;
    obj->field_1c = 0;
    color = val;
    obj->field_04 = (short)(obj->field_04 - 16);
    obj->field_20 = 0x0c00;
    obj->field_1e = (short)(tmp - (obj->field_3c >> 4));

    color = (color << 8) | val;
    color = (color << 8) | val;

    fn_425720(obj, g_00a2d814, color, 1);

    if (obj->field_04 <= 0)
        obj->field_00 = 0;
}
