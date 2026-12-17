/*
 * probes/r_484a10/cand.c -- Clean C reconstruction of 0x00484a10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484a10..0x00484ac0 (TU 83, 174 B code / 176 B span).
 * - Semantics: __fastcall method (ecx=this, edx=param2, stack param3).
 *   param2 must be 0x3d and param3 must be 0x168; on mismatch the diagnostic
 *   triple (+0x14 error code, +0x18 expected value, +0x1c actual value) is
 *   written into the vtable object and vtbl->fn0(self) is invoked.
 *   The object is then wiped (0x168 bytes) with its vtable pointer restored,
 *   fn_492ce0(self) runs, and the defaults are installed: field_28 = 1.0,
 *   field_10 = 0x64, the +0x40..+0x4c block and the +0x50/+0x60 pairs zeroed.
 * - Structs: Obj484a10 (0x168 B image) and Obj484a10Vt (diagnostic vtable).
 * - Externals: fn_492ce0 (base init called after the wipe).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj484a10 {
    struct Obj484a10Vt *vt; /* +0x00 */
    int field_04;           /* +0x04 */
    int field_08;           /* +0x08 */
    int field_0c;           /* +0x0c */
    int field_10;           /* +0x10 */
    int field_14;           /* +0x14 */
    int field_18;           /* +0x18 */
    int field_1c;           /* +0x1c */
    int field_20;           /* +0x20 */
    int field_24;           /* +0x24 */
    double field_28;        /* +0x28 */
    int field_30;           /* +0x30 */
    int field_34;           /* +0x34 */
    int field_38;           /* +0x38 */
    int field_3c;           /* +0x3c */
    int field_40;           /* +0x40 */
    int field_44;           /* +0x44 */
    int field_48;           /* +0x48 */
    int field_4c;           /* +0x4c */
    int field_50[4];        /* +0x50..+0x5f */
    int field_60[4];        /* +0x60..+0x6f */
    int field_70[62];       /* +0x70..+0x167 */
} Obj484a10;

typedef struct Obj484a10Vt {
    void (__fastcall *fn0)(Obj484a10 *self);
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14; /* error code reported to the vtable */
    int field_18; /* expected value reported to the vtable */
    int field_1c; /* actual value reported to the vtable */
} Obj484a10Vt;

extern void __fastcall fn_492ce0(Obj484a10 *self);

void __fastcall t_484a10(Obj484a10 *self, int param2, int param3)
{
    int i;

    self->field_04 = 0;
    if (param2 != 0x3d) {
        self->vt->field_14 = 10;
        self->vt->field_18 = 0x3d;
        self->vt->field_1c = param2;
        self->vt->fn0(self);
    }
    if (param3 != 0x168) {
        self->vt->field_14 = 0x13;
        self->vt->field_18 = 0x168;
        self->vt->field_1c = param3;
        self->vt->fn0(self);
    }
    {
        Obj484a10Vt *vt = self->vt;
        int *words = (int *)self;
        for (i = 0; i < (int)(sizeof(*self) / sizeof(int)); i++) {
            words[i] = 0;
        }
        self->vt = vt;
    }
    self->field_0c = 0;
    fn_492ce0(self);
    self->field_08 = 0;
    self->field_14 = 0;
    self->field_3c = 0;
    {
        int *words = &self->field_40;
        for (i = 0; i < 4; i++) {
            words[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        self->field_50[i] = 0;
        self->field_60[i] = 0;
    }
    self->field_28 = 1.0;
    self->field_10 = 0x64;
}
