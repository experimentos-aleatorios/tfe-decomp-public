/*
 * probes/r_498b00/READABLE.c -- Clean C reconstruction of 0x00498b00 (61 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498b00 (TU 101, GAME).
 * - Semantics: Copies two dwords from self->p14 to self->p164 (+0x10,+0x14),
 *   calls fn_498620/fn_498600 on self->p164, then copies the two dwords back.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Sub164 {
    unsigned char pad0[0x10];
    int field10;
    int field14;
} Sub164;

typedef struct Sub14 {
    int field0;
    int field4;
} Sub14;

typedef struct Obj498b00 {
    unsigned char pad0[0x14];
    Sub14 *p14;
    unsigned char pad18[0x164 - 0x18];
    Sub164 *p164;
} Obj498b00;

extern void __fastcall fn_498620(Sub164 *p);
extern void __fastcall fn_498600(Sub164 *p);

void __fastcall t_498b00(Obj498b00 *self)
{
    Sub164 *sub;

    sub = self->p164;
    sub->field10 = self->p14->field0;
    sub->field14 = self->p14->field4;

    fn_498620(sub);
    fn_498600(sub);

    self->p14->field0 = sub->field10;
    self->p14->field4 = sub->field14;
}
