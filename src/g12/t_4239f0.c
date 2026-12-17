/*
 * probes/r_4239f0/cand.c -- Clean C reconstruction of 0x004239f0 (113 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004239f0..0x00423a61 (TU 12, 113 B code / 128 B span).
 * - Semantics: Looks up a resource by index in g_00a30b5c; if non-null,
 *   initializes fields on the output object, including three fn_418dd0()
 *   random-derived values.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Signature: __fastcall, 4 args total (ECX unused, EDX=obj, 2 stack args;
 *   first stack arg unused), ret $8.
 */

typedef struct Obj4239f0 {
    short field_00;             /* +0x00 */
    char  pad_02[4];            /* +0x02 */
    short field_06;             /* +0x06 */
    int   field_08;             /* +0x08 */
    int   field_0c;             /* +0x0C */
    char  pad_10[12];           /* +0x10 */
    short field_1c;             /* +0x1C */
    short field_1e;             /* +0x1E */
    short field_20;             /* +0x20 */
    char  pad_22[18];           /* +0x22 */
    short field_34;             /* +0x34 */
    char  pad_36[2];            /* +0x36 */
    short field_38;             /* +0x38 */
    short field_3a;             /* +0x3A */
    short field_3c;             /* +0x3C */
    short field_3e;             /* +0x3E */
    int   field_40;             /* +0x40 */
} Obj4239f0;

extern int g_00a30b5c[];
extern int __fastcall fn_418dd0(void);

void __fastcall t_4239f0(int unused_ecx, Obj4239f0 *obj, int unused_stack, int idx)
{
    int val;

    val = g_00a30b5c[idx];
    if (val != 0) {
        obj->field_08 = val;
        obj->field_0c = 0;
        obj->field_00 = 0x11;
        obj->field_1e = 0;
        obj->field_1c = 0;
        {
            short r;
            obj->field_20 = (short)(fn_418dd0() & 0xfff);
            obj->field_34 = (short)((fn_418dd0() & 0x7ff) + obj->field_20);
            obj->field_40 = 0;
            r = (short)(fn_418dd0() & 7);
            obj->field_06 = 6;
            r = (short)(r + 7);
            obj->field_3a = 0;
            obj->field_3c = r;
            obj->field_3e = 0;
            obj->field_38 = 0;
        }
    }
}
