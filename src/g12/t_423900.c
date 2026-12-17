/*
 * probes/r_423900/READABLE.c -- Clean C reconstruction of 0x00423900 (185 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423900..0x004239c0 (TU 12, GAME).
 * - Semantics: Looks up an object by index in g_00a30b5c; if present and active
 *   (field_20, field_244 non-null), iterates 48 child slots at +0x30. For each
 *   occupied slot whose child has field_3c non-zero, allocates a 0x14-byte object
 *   via fn_424b60, initializes it (clears +08/+0c, copies from child via fn_40c460),
 *   and fills randomised color/timer fields using fn_418dd0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj423900 {
    char pad0[0x20];
    int field_20;
    char pad24[0x0C];
    struct Child423900 *slots[48]; /* 0x30 */
    char padF0[0x154];
    int field_244;
} Obj423900;

typedef struct Child423900 {
    char pad0[0x3C];
    int field_3c;
} Child423900;

typedef struct Alloc423900 {
    char pad0[0x08];
    int field_08;
    int field_0c;
    char pad10[0x04];
    char field_14[0x10];
    short field_24;
    short field_26;
    short field_28;
    char pad2A[2];
    short field_2c;
    short field_2e;
    short field_30;
    char pad32[0x0C];
    short field_3e;
    char pad40[4];
    int field_44;
} Alloc423900;

extern Obj423900 *g_00a30b5c[];

extern Alloc423900 *__fastcall fn_424b60(int a, int b, int c, int d);
extern void __fastcall fn_40c460(void *src, void *dst);
extern int __cdecl fn_418dd0(void);

void __stdcall t_423900(int unused, int index)
{
    Obj423900 *obj;
    int i;
    Child423900 **slot;
    Alloc423900 *a;

    obj = g_00a30b5c[index];
    if (obj == 0) {
        return;
    }
    if (obj->field_20 == 0) {
        return;
    }
    if (obj->field_244 == 0) {
        return;
    }

    slot = obj->slots;
    i = 48;
    do {
        Child423900 *child = *slot;
        if (child != 0 && child->field_3c != 0) {
            a = fn_424b60(0, 0x14, 0, 0);
            if (a != 0) {
                int v;
                a->field_08 = 0;
                a->field_0c = 0;
                fn_40c460(*slot, a->field_14);
                v = (fn_418dd0() & 0x1f) + 0x64;
                a->field_30 = (short)v;
                a->field_2e = (short)v;
                a->field_2c = (short)v;
                v = (fn_418dd0() & 7) + 0x14;
                a->field_24 = 0;
                a->field_26 = (short)0xfffb;
                a->field_3e = (short)v;
                a->field_28 = 0;
                a->field_44 = 0x3e2800;
            }
        }
        slot++;
        i--;
    } while (i != 0);
}
