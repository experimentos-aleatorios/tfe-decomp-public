/*
 * probes/r_492f40/READABLE.c -- Clean C reconstruction of 0x00492f40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00492f40..0x00492f52 (18 B code, 32 B span).
 * - Semantics: Sets (*self)->field14 = 0x35 and (*self)->field18 = arg,
 *   then tail-jumps through (*self)->vptr0 with ecx=self, edx=*self.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj {
    void (__fastcall *vptr0)(struct Obj **self, struct Obj *obj);
    char pad4[0x10];
    int field14;
    int field18;
} Obj;

void __fastcall t_492f40(Obj **self, int arg)
{
    Obj *obj;

    obj = *self;
    obj->field14 = 0x35;
    obj = *self;
    obj->field18 = arg;
    obj = *self;
    obj->vptr0(self, obj);
}
