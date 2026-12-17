/*
 * probes/r_47eac0/READABLE.c -- Clean C reconstruction of 0x0047eac0 (97 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047eac0 (TU 81, GAME); __fastcall with 4 stack args (ret $0x10).
 * - Semantics: initializes an object. Stores arg5 at +0x00, calls fn_4a7190(arg6)
 *   and stores its result at +0x1c, allocates arg4*16 bytes via fn_49d140 and
 *   stores the pointer at +0x18. On allocation failure returns 0; otherwise
 *   stores align8(arg2) at +0x04, arg3 at +0x08, arg4 at +0x0c, calls
 *   fn_47ea90(self) and returns 1.
 * - No globals or string literals are referenced by this function.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj47eac0 {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    void *field_18;
    int field_1c;
} Obj47eac0;

extern int __cdecl fn_4a7190(int arg);
extern void *__cdecl fn_49d140(int size);
extern void __fastcall fn_47ea90(Obj47eac0 *self);

int __fastcall t_47eac0(Obj47eac0 *self, int arg2, int arg3, int arg4, int arg5, int arg6)
{
    void *p;

    self->field_00 = arg5;
    self->field_1c = fn_4a7190(arg6);
    p = fn_49d140(arg4 << 4);
    self->field_18 = p;
    if (p == 0) {
        return 0;
    }
    self->field_04 = (arg2 + 7) & ~7;
    self->field_08 = arg3;
    self->field_0c = arg4;
    fn_47ea90(self);
    return 1;
}
