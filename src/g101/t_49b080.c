/*
 * probes/r_49b080/cand.c -- reconstruction of 0x0049b080 (252 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049b080..0x0049b17c (TU 101, GAME).
 * - Semantics: Set up part pointers for current frame. If field_a4 table
 *   present, select entry by field_144->field_20, copy count to field_ec,
 *   resolve indices via field_3c stride 0x54 into field_f0[], copy params
 *   to field_134..field_140. Else validate field_34 <= 4 via vcall on
 *   field_0, build sequential pointers, set defaults (0,0x3f,0,0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj Obj;

typedef struct AnimEntry {
    int count;
    int indices[4];
    int param134;
    int param138;
    int param13c;
    int param140;
} AnimEntry;

typedef struct Sub144 {
    char pad[0x20];
    int field_20;
} Sub144;

typedef struct ErrObj {
    void (__fastcall *vfn)(Obj *self);
    char pad04[0x10];
    int field_14;
    int field_18;
    int field_1c;
} ErrObj;

struct Obj {
    ErrObj *field_0;
    char pad04[0x30];
    int field_34;
    char pad38[4];
    char *field_3c;
    char pad40[0x64];
    AnimEntry *field_a4;
    char pada8[0x44];
    int field_ec;
    char *field_f0[4];
    char pad100[0x34];
    int field_134;
    int field_138;
    int field_13c;
    int field_140;
    Sub144 *field_144;
};

void __fastcall t_49b080(Obj *self)
{
    AnimEntry *tbl;

    tbl = self->field_a4;
    if (tbl != 0) {
        AnimEntry *entry;
        int i;

        entry = &tbl[self->field_144->field_20];
        self->field_ec = entry->count;
        for (i = 0; i < entry->count; i++)
            self->field_f0[i] = self->field_3c + entry->indices[i] * 0x54;
        self->field_134 = entry->param134;
        self->field_138 = entry->param138;
        self->field_13c = entry->param13c;
        self->field_140 = entry->param140;
    } else {
        if (self->field_34 > 4) {
            self->field_0->field_14 = 0x18;
            self->field_0->field_18 = self->field_34;
            self->field_0->field_1c = 4;
            self->field_0->vfn(self);
        }
        {
            int i;

            self->field_ec = self->field_34;
            for (i = 0; i < self->field_34; i++)
                self->field_f0[i] = self->field_3c + i * 0x54;
        }
        self->field_134 = 0;
        self->field_138 = 0x3f;
        self->field_13c = 0;
        self->field_140 = 0;
    }
}
