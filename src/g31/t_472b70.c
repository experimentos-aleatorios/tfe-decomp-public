/*
 * probes/r_472b70/READABLE.c -- Clean C reconstruction of 0x00472b70
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472b70..0x00472c80 (266 B code / 272 B span, TU 31).
 * - Semantics: Computes render flags from object state and arg5, validates
 *   against globals, calls setup helpers (fn_472930, fn_472990, fn_4729f0),
 *   optionally calls fn_4728e0, stores flags into self+0x564, and calls
 *   fn_45d510 when sub-object field_14 is zero.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 272/272 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Sub578 {
    char pad0[0x14];
    int field_14;
} Sub578;

typedef struct Obj472b70 {
    char pad0[0x564];
    int field_564;
    char pad568[0x10];
    Sub578 *field_578;
    int field_57c;
} Obj472b70;

extern int g_00a86134;
extern int g_00a86138;
extern int g_00a8613c;

extern int __fastcall fn_45d510(int a, int b, int flags);
extern int __fastcall fn_4728e0(Sub578 *p, int v);
extern int __fastcall fn_472930(Obj472b70 *self, int flags, int a4);
extern int __fastcall fn_472990(Obj472b70 *self, int flags);
extern int __fastcall fn_4729f0(Obj472b70 *self, int a2, int a3, int a4, int flags);

int __fastcall t_472b70(Obj472b70 *self, int a2, int a3, int a4, int a5)
{
    Sub578 *sub;
    int flags;
    int f57c;

    f57c = self->field_57c;
    sub = self->field_578;

    if (f57c != 0) {
        flags = 0x200;
    } else if (sub->field_14 == 0) {
        flags = a5 & 0xFF00;
    } else {
        flags = 0;
    }

    if (f57c == 0 && flags == 0x100) {
        if (a4 != g_00a8613c || a2 >= g_00a86134 || a3 >= g_00a86138) {
            flags = 0;
        }
    }

    if (!fn_472930(self, flags, a4))
        return 0;
    if (!fn_472990(self, flags))
        return 0;
    if (!fn_4729f0(self, a2, a3, a4, flags))
        return 0;

    if (flags != 0 && a4 == g_00a8613c) {
        if (!fn_4728e0(sub, 8))
            return 0;
    }

    self->field_564 = flags;
    if (sub->field_14 == 0) {
        fn_45d510(a2, a3, flags);
    }

    return 1;
}
