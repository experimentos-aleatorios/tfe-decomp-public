/*
 * probes/r_44b240/READABLE.c -- Clean C reconstruction of 0x0044b240 (76 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044b240 (TU 24, 76 B code / 80 B span).
 * - Semantics: Guard on self and self->field_20; convert fixed-point fields at
 *   +0x200/+0x208 to integer coords by shifting right 8 and call fn_44a690;
 *   call fn_44e920(self, self->field_20, g_00a5c680, &self->field_230); if
 *   self->field_28 is non-null, call fn_44ef30(self).
 * - Globals/structs: Obj44b240 typed from accessed offsets; g_00a5c680 as
 *   extern byte array.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (80/80 B span, 0 differing), verify --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

typedef struct Obj44b240 {
    unsigned char pad0[0x20];
    void *field_20;
    unsigned char pad24[0x04];
    void *field_28;
    unsigned char pad2c[0x1d4];
    int field_200;
    unsigned char pad204[0x04];
    int field_208;
    unsigned char pad20c[0x24];
    unsigned char field_230;
} Obj44b240;

extern unsigned char g_00a5c680[];

extern void __fastcall fn_44a690(Obj44b240 *self, int x, int y);
extern void __fastcall fn_44e920(Obj44b240 *self, void *field_20, unsigned char *global, unsigned char *buf);
extern void __fastcall fn_44ef30(Obj44b240 *self);

void __fastcall t_44b240(Obj44b240 *self)
{
    int y;
    int x;

    if (self == 0) {
        return;
    }
    if (self->field_20 == 0) {
        return;
    }

    y = self->field_208 >> 8;
    x = self->field_200 >> 8;
    fn_44a690(self, x, y);
    fn_44e920(self, self->field_20, g_00a5c680, &self->field_230);

    if (self->field_28 != 0) {
        fn_44ef30(self);
    }
}
