/*
 * probes/r_497da0/READABLE.c -- Clean C reconstruction of 0x00497da0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497da0..0x00497dc4 (36 B code, 48 B span incl. padding).
 * - Semantics: __fastcall(ecx=this). Calls fn_497c00(self, edx=0x7f, arg8=7).
 *   Returns 0 on failure; on success clears fields at +0x08/+0x0c and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj497da0 {
    char pad0[8];
    int field8;
    int fieldC;
} Obj497da0;

extern int __fastcall fn_497c00(Obj497da0 *self, int edx, int arg8);

int __fastcall t_497da0(Obj497da0 *self)
{
    if (fn_497c00(self, 0x7f, 7) == 0)
        return 0;
    self->field8 = 0;
    self->fieldC = 0;
    return 1;
}
