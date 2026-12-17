/*
 * src/game/t_484ea0.c -- Clean C reconstruction of 0x00484ea0 (234 B code / 240 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484ea0 (TU 83). Entity spawn/reset routine.
 * - Semantics: if field_10 != 100, configures a callback object (sets mode 0x12,
 *   copies field_10 into it, invokes its virtual method). Lazily allocates a
 *   0x348-byte buffer through a second callback when field_3c is null. Sets
 *   field_30 = 8, calls fn_484e80(self, 0x4b, 1) and fn_484f90(self), clears
 *   three 16-byte state arrays (to 0, 1, 5), resets a block of status fields
 *   (with field_b0 = 1 only if field_30 > 8), and finishes via fn_485050(self).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 240/240 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Callback0 {
    void (__fastcall *fn)(void *self); /* +0x00 */
    char pad04[0x10];                  /* +0x04 */
    int mode;                          /* +0x14 */
    int arg;                           /* +0x18 */
} Callback0;

typedef struct Callback4 {
    void *(__fastcall *alloc)(void *self, int edx, int size); /* +0x00 */
} Callback4;

typedef struct This {
    Callback0 *cb0;         /* +0x00 */
    Callback4 *cb4;         /* +0x04 */
    char pad08[8];          /* +0x08 */
    int field_10;           /* +0x10 */
    char pad14[0x1c];       /* +0x14 */
    int field_30;           /* +0x30 */
    char pad34[8];          /* +0x34 */
    void *field_3c;         /* +0x3c */
    char pad40[0x30];       /* +0x40 */
    char state0[16];        /* +0x70 */
    char state1[16];        /* +0x80 */
    char state2[16];        /* +0x90 */
    int field_a0;           /* +0xa0 */
    int field_a4;           /* +0xa4 */
    int field_a8;           /* +0xa8 */
    int field_ac;           /* +0xac */
    int field_b0;           /* +0xb0 */
    int field_b4;           /* +0xb4 */
    int field_b8;           /* +0xb8 */
    int field_bc;           /* +0xbc */
    int field_c0;           /* +0xc0 */
    int field_c4;           /* +0xc4 */
    char padc8[4];          /* +0xc8 */
    char flag_cc;           /* +0xcc */
    char padcd;             /* +0xcd */
    short flag_ce;          /* +0xce */
    short flag_d0;          /* +0xd0 */
} This;

extern void __fastcall fn_484e80(This *self, int edx, int arg);
extern void __fastcall fn_484f90(This *self);
extern void __fastcall fn_485050(This *self);

void __fastcall t_484ea0(This *self)
{
    int i;

    if (self->field_10 != 100) {
        self->cb0->mode = 0x12;
        self->cb0->arg = self->field_10;
        self->cb0->fn(self);
    }

    if (self->field_3c == 0) {
        self->field_3c = self->cb4->alloc(self, 0, 0x348);
    }

    self->field_30 = 8;
    fn_484e80(self, 0x4b, 1);
    fn_484f90(self);

    for (i = 0; i < 16; i++) {
        self->state0[i] = 0;
        self->state1[i] = 1;
        self->state2[i] = 5;
    }

    self->field_a4 = 0;
    self->field_a0 = 0;
    self->field_a8 = 0;
    self->field_ac = 0;
    self->field_b0 = 0;
    if (self->field_30 > 8) {
        self->field_b0 = 1;
    }

    self->field_b4 = 0;
    self->field_b8 = 0;
    self->field_bc = 0;
    self->field_c0 = 0;
    self->field_c4 = 0;
    self->flag_cc = 0;
    self->flag_ce = 1;
    self->flag_d0 = 1;
    fn_485050(self);
}
