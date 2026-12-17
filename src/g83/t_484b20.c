/*
 * probes/r_484b20/READABLE.c -- Clean C reconstruction of 0x00484b20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484b20..0x00484c13 (243 B code / 256 B span, TU 83).
 * - Semantics: __fastcall method on object `this`. Dispatches on this->field_10
 *   (0x65/0x66: bounds-check plus callback through obj@0x144; 0x67: skip;
 *   otherwise: report error through obj0). Then loops while
 *   obj@0x144->field_10 == 0, invoking callbacks over field_e8 entries.
 *   Finally invokes callbacks on +0x154 and +0x14, then fn_4938c0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 256/256 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct This This;

typedef struct ObjA {
    void (__fastcall *fn0)(This *self);
    char pad4[0x10];
    int field_14;
    int field_18;
} ObjA;

typedef struct ObjB {
    void (__fastcall *fn0)(This *self);
    char pad4[4];
    void (__fastcall *fn8)(This *self);
    char padC[4];
    int field_10;
} ObjB;

typedef struct ObjC {
    char pad0[4];
    int (__fastcall *fn4)(This *self, int arg);
} ObjC;

typedef struct ObjD {
    char pad0[0x10];
    void (__fastcall *fn10)(This *self);
} ObjD;

typedef struct ObjE {
    void (__fastcall *fn0)(This *self);
    unsigned int field_4;
    unsigned int field_8;
} ObjE;

struct This {
    ObjA *obj0;
    char pad4[4];
    ObjE *obj8;
    char padC[4];
    int field_10;
    ObjD *obj14;
    char pad18[4];
    unsigned int field_1c;
    char pad20[0xb8];
    unsigned int field_d8;
    char padDC[0xc];
    unsigned int field_e8;
    char padEC[0x58];
    ObjB *obj144;
    char pad148[8];
    ObjC *obj150;
    ObjD *obj154;
};

extern void __fastcall fn_4938c0(This *self);

void __fastcall t_484b20(This *self)
{
    unsigned int i;
    int code = 0x16;

    if (self->field_10 != 0x65 && self->field_10 != 0x66) {
        if (self->field_10 != 0x67) {
            self->obj0->field_14 = 0x12;
            self->obj0->field_18 = self->field_10;
            self->obj0->fn0(self);
        }
    } else {
        if (self->field_d8 < self->field_1c) {
            self->obj0->field_14 = 0x42;
            self->obj0->fn0(self);
        }
        self->obj144->fn8(self);
    }

    if (self->obj144->field_10 == 0) {
        do {
            self->obj144->fn0(self);
            for (i = 0; i < self->field_e8; i++) {
                if (self->obj8) {
                    self->obj8->field_4 = i;
                    self->obj8->field_8 = self->field_e8;
                    self->obj8->fn0(self);
                }
                if (self->obj150->fn4(self, 0) == 0) {
                    self->obj0->field_14 = code;
                    self->obj0->fn0(self);
                }
            }
            self->obj144->fn8(self);
        } while (self->obj144->field_10 == 0);
    }

    self->obj154->fn10(self);
    self->obj14->fn10(self);
    fn_4938c0(self);
}
