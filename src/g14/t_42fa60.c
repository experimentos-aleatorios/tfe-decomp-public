/*
 * probes/r_42fa60/READABLE.c -- Clean C reconstruction of 0x0042fa60 (81 B + 15 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042fa60..0x0042fabf (TU 14).
 * - Callees: fn_42f560 (0x0042f560), fn_430790 (0x00430790).
 * - Semantics: __fastcall entry: if (self->flags & 1) is clear, adjust arg2 by +0xc and call
 *   fn_430790(self, 0, 0, 0x25, arg2+0xc), then return (self->w2c2 <= 0). Otherwise if
 *   arg2->b30 == 0x82, call fn_42f560(self, 0x12, 0x100000) and return 1; else return 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Obj {
    unsigned char pad0[0x248];
    unsigned char flags;
    unsigned char pad1[0x2c2 - 0x249];
    short w2c2;
} Obj;

typedef struct Arg2 {
    unsigned char pad[0x30];
    unsigned char b30;
} Arg2;

extern void __fastcall fn_42f560(Obj *a, int b, int c);
extern void __fastcall fn_430790(Obj *a, int b, int c, int d, int e);

int __fastcall t_42fa60(Obj *self, Arg2 *arg2, int unused)
{
    if (!(self->flags & 1)) {
        arg2 = (Arg2 *)((char *)arg2 + 0xc);
        fn_430790(self, 0, 0, 0x25, arg2);
        return self->w2c2 <= 0;
    }
    if (arg2->b30 == 0x82) {
        fn_42f560(self, 0x12, 0x100000);
        return 1;
    }
    return 0;
}
