/*
 * probes/r_4210b0/cand.c -- Clean C reconstruction of 0x004210b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004210b0..0x00421116 (102 B code / 112 B span, TU 12).
 * - Semantics: Clears a flag byte, masks a state field, conditionally checks
 *   fn_4201e0(4) or a bit in +0x24C to decide between fn_420c70, setting
 *   +0x305 to 4, or setting +0x305 to 0. Then masks word flags at +0x2E8 on
 *   self and on the object at +0x18.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj {
    char pad0[0x18];
    struct Obj *field18;        /* 0x18 */
    char pad1C[0x24C - 0x1C];
    unsigned int field24C;      /* 0x24C */
    char pad250[0x294 - 0x250];
    unsigned int field294;      /* 0x294 */
    char pad298[0x2E8 - 0x298];
    unsigned short field2E8;    /* 0x2E8 */
    char pad2EA[0x305 - 0x2EA];
    unsigned char field305;     /* 0x305 */
    char pad306[0x309 - 0x306];
    unsigned char field309;     /* 0x309 */
} Obj;

extern int __fastcall fn_4201e0(int a);
extern void __fastcall fn_420c70(Obj *self);

void __fastcall t_4210b0(Obj *self, unsigned char flag)
{
    unsigned int v;

    v = self->field294;
    self->field309 = 0;
    v &= ~0x18u;
    self->field294 = v;

    if (flag)
        goto main;
    if (fn_4201e0(4))
        goto main;
    self->field305 = 0;
    goto tail;

main:
    if (self->field24C & 0x100u) {
        fn_420c70(self);
    } else {
        self->field305 = 4;
    }

tail:
    self->field2E8 &= 0xFF40u;
    self->field18->field2E8 &= 0xFFDFu;
}
