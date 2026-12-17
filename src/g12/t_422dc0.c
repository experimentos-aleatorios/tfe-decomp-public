/*
 * probes/r_422dc0/READABLE.c -- Clean C reconstruction of 0x00422dc0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422dc0..0x00422ef0 (304 B).
 * - Semantics: Copies 3 shorts from *a into a local, then makes 7 calls to
 *   fn_424b60(&local, 1, b, 0) with different local short adjustments between
 *   calls. For each non-NULL return, sets ret->field_04 and ret->field_3c to 0x40.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 304/304 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Vec3s {
    short x;
    short y;
    short z;
} Vec3s;

typedef struct Ret42 {
    char pad0[4];
    short field_04;
    char pad6[0x36];
    short field_3c;
} Ret42;

extern Ret42 *__fastcall fn_424b60(Vec3s *pos, int a2, void *a3, int a4);

void __fastcall t_422dc0(Vec3s *a, int unused, void *b)
{
    Vec3s v;
    Ret42 *r;

    (void)unused;

    v.x = a->x;
    v.y = a->y;
    v.z = a->z;

    r = fn_424b60(&v, 1, b, 0);
    if (r) {
        r->field_04 = 0x40;
        r->field_3c = 0x40;
    }

    v.x += (short)0xFFB5;
    r = fn_424b60(&v, 1, b, 0);
    if (r) {
        r->field_04 = 0x40;
        r->field_3c = 0x40;
    }

    v.x += 0x96;
    r = fn_424b60(&v, 1, b, 0);
    if (r) {
        r->field_04 = 0x40;
        r->field_3c = 0x40;
    }

    v.x += (short)0xFFB5;
    v.z += (short)0xFFB5;
    r = fn_424b60(&v, 1, b, 0);
    if (r) {
        r->field_04 = 0x40;
        r->field_3c = 0x40;
    }

    v.z += 0x96;
    r = fn_424b60(&v, 1, b, 0);
    if (r) {
        r->field_04 = 0x40;
        r->field_3c = 0x40;
    }

    v.z += (short)0xFFB5;
    v.y += (short)0xFFB5;
    r = fn_424b60(&v, 1, b, 0);
    if (r) {
        r->field_04 = 0x40;
        r->field_3c = 0x40;
    }

    v.y += 0x96;
    r = fn_424b60(&v, 1, b, 0);
    if (r) {
        r->field_04 = 0x40;
        r->field_3c = 0x40;
    }
}
