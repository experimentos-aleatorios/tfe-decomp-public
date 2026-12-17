/*
 * probes/r_428e80/cand.c -- Clean C reconstruction of 0x00428e80 (73 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00428e80..0x00428ed0 (TU 13, GAME).
 * - Semantics: dispatches on fn_4273e0 result (masked to byte): 0 -> fn_428a00,
 *   1 -> fn_426b10 with (this->field_8 or 0 depending on word at +0x3e) and this,
 *       then fn_428e20; other -> return.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj428e80 {
    char pad0[8];
    int field_8;
    char padC[0x32];
    short field_3e;
} Obj428e80;

extern int __fastcall fn_4273e0(Obj428e80 *self);
extern void __fastcall fn_426b10(int arg, Obj428e80 *self);
extern void __fastcall fn_428e20(Obj428e80 *self);
extern void __fastcall fn_428a00(Obj428e80 *self);

void __fastcall t_428e80(Obj428e80 *self)
{
    int result;

    result = fn_4273e0(self) & 0xff;
    if (result != 0) {
        if (result == 1) {
            fn_426b10(self->field_3e != 0 ? self->field_8 : 0, self);
            fn_428e20(self);
        }
    } else {
        fn_428a00(self);
    }
}
