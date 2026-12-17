/*
 * probes/r_49b380/cand.c -- Clean C reconstruction of 0x0049b380 (114 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049b380..0x0049b3f2 (114 B code, 128 B span incl. padding)
 * - TU 101, __fastcall (this in ECX).
 * - Semantics: Call virtual slot2 at this->vtbl164 (ECX=this), then switch on
 *   this->state->field_14:
 *     case 0: field_14 = 2; if (field_B0 == 0) field_20++; break;
 *     case 1: field_14 = 2; break;
 *     case 2: if (field_B0 != 0) field_14 = 1; field_20++; break;
 *   Then increment state->field_18.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct State {
    int pad0[5];          /* 0x00..0x13 */
    int field_14;         /* 0x14 */
    int field_18;         /* 0x18 */
    int pad1c;            /* 0x1c */
    int field_20;         /* 0x20 */
} State;

typedef struct Vtbl164 {
    void (__fastcall *slot0)(void *self);
    void (__fastcall *slot1)(void *self);
    void (__fastcall *slot2)(void *self);
} Vtbl164;

typedef struct This {
    char pad0[0xB0];
    int field_B0;         /* 0xB0 */
    char padB4[0x144 - 0xB4];
    State *state;         /* 0x144 */
    char pad148[0x164 - 0x148];
    Vtbl164 *vtbl164;     /* 0x164 */
} This;

void __fastcall t_49b380(This *self)
{
    State *st;

    st = self->state;
    self->vtbl164->slot2(self);

    switch (st->field_14) {
    case 0:
        st->field_14 = 2;
        if (self->field_B0 == 0)
            st->field_20++;
        break;
    case 1:
        st->field_14 = 2;
        break;
    case 2:
        if (self->field_B0 != 0)
            st->field_14 = 1;
        st->field_20++;
        break;
    }
    st->field_18++;
}
