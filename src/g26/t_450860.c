/*
 * probes/r_450860/READABLE.c -- Clean C reconstruction of 0x00450860 (56 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00450860 (TU 26, GAME).
 * - Semantics: Advances an object's timer word at +0x16 by 0x20, initializes
 *   a subobject at +0x14 via fn_424b60(self+0x14, 3, self->field_44, 0),
 *   triggers fn_42e740(sign-extended g_00a37c76, 0x2666, 2, 0), then clears
 *   the word at +0x02.
 * - Direct callers: 2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj450860 {
    char pad0[2];
    short field_02;
    char pad4[0x10];
    char field_14[2];
    short field_16;
    char pad18[0x2c];
    int field_44;
} Obj450860;

extern short g_00a37c76;
extern void __fastcall fn_424b60(void *ecx, int edx, int a3, int a4);
extern void __fastcall fn_42e740(int ecx, int edx, int a3, int a4);

void __fastcall t_450860(Obj450860 *self)
{
    self->field_16 += 0x20;
    fn_424b60(self->field_14, 3, self->field_44, 0);
    fn_42e740((int)g_00a37c76, 0x2666, 2, 0);
    self->field_02 = 0;
}
