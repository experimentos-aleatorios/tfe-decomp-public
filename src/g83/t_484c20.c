/*
 * probes/r_484c20/cand.c -- Clean C reconstruction of 0x00484c20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484c20..0x00484c90 (112 B, TU 83, GAME).
 * - Semantics: __fastcall method (this in ECX, flag in EDX). If field_10 != 100,
 *   writes type 18 and field_10 into sub-object at +0 and calls its slot 0.
 *   If flag != 0, calls fn_484ad0(self, 0). Then dispatches through embedded
 *   function-pointer slots on +0, +0x14, calls fn_494180, dispatches on +0x144,
 *   clears field_d8, and sets field_10 to 101 or 102 based on field_a8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj484c20 Obj484c20;

typedef struct Sub0 {
    void (__fastcall *slot0)(Obj484c20 *self);
    char pad4[0x0C];
    void (__fastcall *slot10)(Obj484c20 *self);
    int field_14;
    int field_18;
} Sub0;

typedef struct Sub14 {
    char pad0[8];
    void (__fastcall *slot8)(Obj484c20 *self);
} Sub14;

typedef struct Sub144 {
    void (__fastcall *slot0)(Obj484c20 *self);
} Sub144;

struct Obj484c20 {
    Sub0 *field_0;
    char pad4[0x0C];
    int field_10;
    Sub14 *field_14;
    char pad18[0x90];
    void *field_a8;
    char padac[0x2C];
    int field_d8;
    char paddc[0x68];
    Sub144 *field_144;
};

extern void __fastcall fn_484ad0(Obj484c20 *self, int arg);
extern void __fastcall fn_494180(Obj484c20 *self);

void __fastcall t_484c20(Obj484c20 *self, int flag)
{
    if (self->field_10 != 100) {
        self->field_0->field_14 = 18;
        self->field_0->field_18 = self->field_10;
        self->field_0->slot0(self);
    }
    if (flag) {
        fn_484ad0(self, 0);
    }
    self->field_0->slot10(self);
    self->field_14->slot8(self);
    fn_494180(self);
    self->field_144->slot0(self);
    self->field_d8 = 0;
    if (self->field_a8) {
        self->field_10 = 102;
    } else {
        self->field_10 = 101;
    }
}
