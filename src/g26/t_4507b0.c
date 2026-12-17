/*
 * probes/r_4507b0/READABLE.c -- Clean C reconstruction of 0x004507b0 (45 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004507b0..0x004507dd (TU 26, 45 B code, 48 B span).
 * - Semantics: If self->field_30 is non-NULL, calls fn_40c460(ecx=field_30,
 *   edx=&local_pair) to fill a 2-short pair, then copies them into
 *   out->field_14 and out->field_18. `self` in ecx, `out` in edx (__fastcall).
 * - Layout note: local pair is modeled as `int pair[2]` with short loads/stores
 *   through the stack slots to match the original stack frame and accesses.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct OutObj {
    char pad0[0x14];
    short field_14;
    char pad16[2];
    short field_18;
} OutObj;

typedef struct ThisObj {
    char pad0[0x30];
    void *field_30;
} ThisObj;

extern void __fastcall fn_40c460(void *obj, short *out);

void __fastcall t_4507b0(ThisObj *self, OutObj *out)
{
    void *obj;
    int pair[2];

    obj = self->field_30;
    if (obj) {
        fn_40c460(obj, (short *)pair);
        out->field_14 = (short)pair[0];
        out->field_18 = (short)pair[1];
    }
}
