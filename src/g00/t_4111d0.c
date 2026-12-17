/*
 * cand.c -- reconstruction of 0x004111d0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004111d0..0x0041128f (TU 0, GAME).
 * - __fastcall: ecx = object, edx = flag byte.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef struct S_obj {
    unsigned char pad0[4];
    unsigned char field_04;
    unsigned char field_05;
    unsigned char field_06;
    unsigned char field_07;
    short field_08;
    short field_0a;
    unsigned char field_0c;
    unsigned char field_0d;
    short field_0e;
    short field_10;
    short field_12;
    unsigned char field_14;
    unsigned char field_15;
    short field_16;
    short field_18;
    short field_1a;
    unsigned char field_1c;
    unsigned char field_1d;
    unsigned char pad1e[2];
    short field_20;
    short field_22;
    unsigned char field_24;
    unsigned char field_25;
} S_obj;

extern void __fastcall fn_454d20(void *a, S_obj *b);

void __fastcall t_4111d0(S_obj *obj, unsigned char flag,
    unsigned char a04, unsigned char a08, unsigned char a0c,
    short a10, short a14, short a18, short a1c,
    unsigned char a20, unsigned char a24, unsigned char a28, unsigned char a2c,
    unsigned char a30, unsigned char a34, unsigned char a38, unsigned char a3c,
    short a40, short a44,
    void *a48)
{
    unsigned char f;

    obj->field_07 = 0x2c;
    obj->field_18 = a10;
    obj->field_08 = a10;
    if (flag != 0)
        f = 0x2e;
    else
        f = 0x2c;
    obj->field_12 = a14;
    obj->field_0a = a14;
    obj->field_20 = a18;
    obj->field_10 = a18;
    obj->field_22 = a1c;
    obj->field_1a = a1c;
    obj->field_07 = f;
    obj->field_0c = a20;
    obj->field_14 = a28;
    obj->field_1c = a30;
    obj->field_24 = a38;
    obj->field_0d = a24;
    obj->field_15 = a2c;
    obj->field_1d = a34;
    obj->field_25 = a3c;
    obj->field_04 = a04;
    obj->field_05 = a0c;
    obj->field_06 = a08;
    obj->field_16 = a40;
    obj->field_0e = a44;
    fn_454d20(a48, obj);
}
