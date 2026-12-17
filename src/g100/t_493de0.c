/*
 * probes/r_493de0/READABLE.c -- Clean C reconstruction of 0x00493de0 (165 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493de0..0x00493e85 (TU 100, GAME).
 * - Semantics: Serializes/writes object state. Calls fn_493a40 header/init,
 *   then fn_493a60 with encoded count (field_34 * 3 + 8). If field_1c or
 *   field_18 exceeds 0xFFFF, sets vtbl fields (+0x14=0x28, +0x18=0xFFFF)
 *   and invokes vtbl->fn0 callback. Writes field_30, field_1c, field_18,
 *   field_34 via fn_493a00/fn_493a60, then iterates field_34 elements
 *   (stride 0x54) at field_3c, writing field_00, (field_08<<4)+field_0c,
 *   and field_10 per element via fn_493a00.
 * - Callees: fn_493a00(this, val), fn_493a40(this), fn_493a60(this, val).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj493de0 Obj493de0;
typedef struct Obj493de0Elem Obj493de0Elem;

struct Obj493de0Elem {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    char pad_14[0x40];
}; /* sizeof == 0x54 */

typedef struct Obj493de0Vtbl {
    void (__fastcall *fn0)(Obj493de0 *self);
    char pad_04[0x10];
    int field_14;
    int field_18;
} Obj493de0Vtbl;

struct Obj493de0 {
    Obj493de0Vtbl *vtbl;  /* +0x00 */
    char pad_04[0x14];
    int field_18;         /* +0x18 */
    int field_1c;         /* +0x1c */
    char pad_20[0x10];
    int field_30;         /* +0x30 */
    int field_34;         /* +0x34 */
    char pad_38[4];
    Obj493de0Elem *field_3c; /* +0x3c */
};

extern void __fastcall fn_493a00(Obj493de0 *self, int val);
extern void __fastcall fn_493a40(Obj493de0 *self);
extern void __fastcall fn_493a60(Obj493de0 *self, int val);

void __fastcall t_493de0(Obj493de0 *self)
{
    int i;
    Obj493de0Elem *elem;

    fn_493a40(self);
    fn_493a60(self, self->field_34 * 3 + 8);

    if (self->field_1c > 0xFFFF || self->field_18 > 0xFFFF) {
        self->vtbl->field_14 = 0x28;
        self->vtbl->field_18 = 0xFFFF;
        self->vtbl->fn0(self);
    }

    fn_493a00(self, self->field_30);
    fn_493a60(self, self->field_1c);
    fn_493a60(self, self->field_18);
    fn_493a00(self, self->field_34);

    elem = self->field_3c;
    for (i = 0; i < self->field_34; i++, elem++) {
        fn_493a00(self, elem->field_00);
        fn_493a00(self, elem->field_0c + (elem->field_08 << 4));
        fn_493a00(self, elem->field_10);
    }
}
