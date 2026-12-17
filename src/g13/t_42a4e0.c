/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042a4e0..0x0042a56b (TU 13, GAME)
 * - Semantics: updates object timer/animation fields; on overflow resets flag;
 *   computes index into g_00a31a9e table when timer > 0x230; sets render params
 *   and calls fn_425720.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern short g_00a31a9e[];
extern short g_00a5c66a;
extern int   g_00a2d7ec;

extern void __fastcall fn_425720(void *obj, int a2, int a3, int a4);

typedef struct Obj42A4E0 {
    short field_00;
    char  pad_02[0x1A];
    short field_1c;
    short field_1e;
    short field_20;
    char  pad_22[0x0C];
    short field_2e;
    short field_30;
    char  pad_32[0x04];
    short field_36;
    char  pad_38[0x0C];
    int   field_44;
} Obj42A4E0;

void __fastcall t_42a4e0(Obj42A4E0 *obj)
{
    short ax;

    obj->field_2e += 0x85;
    ax = obj->field_2e;
    obj->field_30 = ax;
    if (ax >= 0x460) {
        obj->field_00 = 0;
        return;
    }

    obj->field_36 = g_00a31a9e[0];
    if (ax > 0x230) {
        int idx;
        idx = ((int)(short)(ax - 0x230) * 8) / 560;
        obj->field_36 = (short)idx;
        obj->field_36 = g_00a31a9e[(short)idx];
    }

    obj->field_1c = 0;
    obj->field_1e = 0x400 - g_00a5c66a;
    obj->field_20 = 0xC00;
    fn_425720(obj, g_00a2d7ec, obj->field_44, 0);
}
