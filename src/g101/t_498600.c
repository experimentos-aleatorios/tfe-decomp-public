/*
 * probes/r_498600/READABLE.c -- Clean C reconstruction of 0x00498600 (25 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498600..0x00498620 (TU 101, 25 B code, 32 B span).
 * - Semantics: Initializes an object: calls fn_498410(this, 0x7f, 7), then
 *   clears two dword fields at offsets 0x18 and 0x1c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj498600 {
    unsigned char pad0[0x18];
    int field18;
    int field1c;
} Obj498600;

extern void __fastcall fn_498410(Obj498600 *this_, int a2, int a3);

void __fastcall t_498600(Obj498600 *this_)
{
    fn_498410(this_, 0x7f, 7);
    this_->field18 = 0;
    this_->field1c = 0;
}
