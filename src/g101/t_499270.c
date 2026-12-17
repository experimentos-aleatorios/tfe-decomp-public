/*
 * probes/r_499270/READABLE.c -- Clean C reconstruction of 0x00499270 (61 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499270..0x004992b0 (TU 101, GAME).
 * - Semantics: Updates an inner state struct at this+0x14c. If flag is nonzero,
 *   sets obj0->field_14 = 4 and invokes obj0 vtable call; then clears
 *   inner->field_34/38, copies this->field_1c to inner->field_30, and sets
 *   inner->field_3c = this->field_e4 * 2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct This This;

typedef struct Obj0 {
    void (__fastcall *fn)(This *self, struct Obj0 *obj);
    char pad04[0x10];
    int field_14;
} Obj0;

typedef struct Inner {
    char pad00[0x30];
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
} Inner;

struct This {
    Obj0 *obj0;
    char pad04[0x18];
    int field_1c;
    char pad20[0xc4];
    int field_e4;
    char padE8[0x64];
    Inner *field_14c;
};

void __fastcall t_499270(This *self, int flag)
{
    Inner *inner;
    int v;

    inner = self->field_14c;
    if (flag) {
        self->obj0->field_14 = 4;
        self->obj0->fn(self, self->obj0);
    }
    v = self->field_1c;
    inner->field_34 = 0;
    inner->field_30 = v;
    inner->field_38 = 0;
    inner->field_3c = self->field_e4 * 2;
}
