/*
 * probes/r_4984e0/READABLE.c -- Clean C reconstruction of 0x004984e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004984e0..0x00498512 (50 B code / 64 B span, TU 101, GAME).
 * - Semantics: Reads inner object at self+0x20 and its sub-object at inner+0x14.
 *   Calls sub->fn_c(inner); if it returns 0, stores error code 0x16 into
 *   inner->state->error and calls inner->state->handler(inner) via the state
 *   pointer/vtable at inner+0x00. Finally copies sub->field_0/field_4 into
 *   self+0x10/self+0x14.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (64/50, differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Inner Inner;

typedef struct State {
    void (__fastcall *handler)(Inner *self);
    char pad4[0x10];
    int error;
} State;

typedef struct SubObj {
    int field_0;
    int field_4;
    char pad8[4];
    int (__fastcall *fn_c)(Inner *self);
} SubObj;

struct Inner {
    State *state;
    char pad4[0x10];
    SubObj *sub;
};

typedef struct Obj {
    char pad0[0x10];
    int field_10;
    int field_14;
    char pad18[8];
    Inner *field_20;
} Obj;

void __fastcall t_4984e0(Obj *self)
{
    Inner *inner;
    SubObj *sub;

    inner = self->field_20;
    sub = inner->sub;
    if (sub->fn_c(inner) == 0) {
        self->field_20->state->error = 0x16;
        self->field_20->state->handler(self->field_20);
    }
    self->field_10 = sub->field_0;
    self->field_14 = sub->field_4;
}
