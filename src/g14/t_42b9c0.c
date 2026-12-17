/*
 * probes/r_42b9c0/READABLE.c -- Clean C reconstruction of 0x0042b9c0 (140 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042b9c0..0x0042ba4c (TU 14).
 * - Semantics: Fastcall on Obj*. Returns 0 early if flags_24c has high bit set, or field_54/field_4c zero,
 *   or fn_424b60(0, 9, field_258, (field_2f3<<16)+0x0709) returns 0. Otherwise if field_2f2<=3 sets
 *   field_30a=0x42, field_30b=0x7f; calls fn_42e740(g_00a37ca2, 0x2666, 0, obj); sets high bit in
 *   flags_24c; returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    unsigned char pad_00[0x4c];
    int field_4c;
    unsigned char pad_50[0x54 - 0x50];
    int field_54;
    unsigned char pad_58[0x24c - 0x58];
    unsigned int flags_24c;
    unsigned char pad_250[0x258 - 0x250];
    int field_258;
    unsigned char pad_25c[0x2f2 - 0x25c];
    unsigned char field_2f2;
    unsigned char field_2f3;
    unsigned char pad_2f4[0x30a - 0x2f4];
    unsigned char field_30a;
    unsigned char field_30b;
} Obj;

extern short g_00a37ca2;
extern int __fastcall fn_424b60(int a, int b, int c, int d);
extern void __fastcall fn_42e740(int a, int b, int c, void *d);

int __fastcall t_42b9c0(Obj *obj)
{
    int v;

    if (!(obj->flags_24c & 0x80000000) && obj->field_54 && obj->field_4c) {
        v = ((unsigned int)obj->field_2f3 << 16) + 0x0709;
        if (fn_424b60(0, 9, obj->field_258, v)) {
            if (obj->field_2f2 <= 3) {
                obj->field_30a = 0x42;
                obj->field_30b = 0x7f;
            }
            fn_42e740((int)g_00a37ca2, 0x2666, 0, obj);
            obj->flags_24c |= 0x80000000;
            return 1;
        }
    }
    return 0;
}