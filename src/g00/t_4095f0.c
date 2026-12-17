/*
 * probes/r_4095f0/READABLE.c -- Clean C reconstruction of 0x004095f0 (206 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004095f0..0x004096c0 (TU 0, GAME region); 7 direct callers.
 * - Semantics: __fastcall void t_4095f0(Obj *p, int a2, int a3). Dispatches on
 *   mode byte p->f302 (+0x302):
 *   - Case 1: if p->f303 != 1, calls fn_4096c0(p); sets p->f303 = 1; calls
 *     v = fn_409740(p, a2); adds (short)(v >> 5) to p->inner->field_44 (+0x44);
 *     and if a3 != 0 adds (short)fn_409860(p, v) to p->inner->field_42 (+0x42).
 *   - Case 2: symmetric with p->f303 = 2 and subtraction from field_44 / field_42.
 *   - Otherwise: calls fn_4096c0(p).
 *   Finally clamps signed short p->inner->field_42 to [0x3c00, 0x4400].
 * - Callees: fn_4096c0, fn_409740, fn_409860.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 208/208 B built, 0 differing bytes vs 206 B target code,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Inner {
    unsigned char _pad[0x42];
    short field_42;
    short field_44;
} Inner;

typedef struct Obj {
    unsigned char _p0[0x20];
    Inner *inner;
    unsigned char _p1[0x302 - 0x24];
    unsigned char f302;
    unsigned char f303;
} Obj;

extern void __fastcall fn_4096c0(Obj *p);
extern int __fastcall fn_409740(Obj *p, int a2);
extern int __fastcall fn_409860(Obj *p, int x);

void __fastcall t_4095f0(Obj *p, int a2, int a3)
{
    int v;

    if (p->f302 == 1) {
        if (p->f303 != 1) {
            fn_4096c0(p);
        }
        p->f303 = 1;
        v = fn_409740(p, a2);
        p->inner->field_44 += (short)(v >> 5);
        if (a3) {
            p->inner->field_42 += (short)fn_409860(p, v);
        }
    } else if (p->f302 == 2) {
        if (p->f303 != 2) {
            fn_4096c0(p);
        }
        p->f303 = 2;
        v = fn_409740(p, a2);
        p->inner->field_44 -= (short)(v >> 5);
        if (a3) {
            p->inner->field_42 -= (short)fn_409860(p, v);
        }
    } else {
        fn_4096c0(p);
    }

    if (p->inner->field_42 > 0x4400) {
        p->inner->field_42 = 0x4400;
    }
    if (p->inner->field_42 < 0x3c00) {
        p->inner->field_42 = 0x3c00;
    }
}
