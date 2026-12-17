/*
 * probes/r_494100/READABLE.c -- Clean C reconstruction of 0x00494100 (117 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00494100 (TU 100, GAME).
 * - Semantics: Wraps object in fn_493a40(0xD8)/fn_493a40(0xD9) bracket.
 *   First loop (4 slots): if field_40[i] non-null, calls fn_493d10(obj, i).
 *   If field_AC == 0, second loop (4 slots): calls fn_493f30(obj, i, 0)
 *   when field_50[i] non-null, and fn_493f30(obj, i, 1) when field_60[i]
 *   non-null.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj494100 {
    char pad0[0x40];
    int field_40[4];
    int field_50[4];
    int field_60[4];
    char pad70[0x3C];
    int field_AC;
} Obj494100;

extern void __fastcall fn_493a40(Obj494100 *obj, int param);
extern void __fastcall fn_493d10(Obj494100 *obj, int slot);
extern void __fastcall fn_493f30(Obj494100 *obj, int slot, int flag);

void __fastcall t_494100(Obj494100 *obj)
{
    int i;

    fn_493a40(obj, 0xD8);

    for (i = 0; i < 4; i++) {
        if (obj->field_40[i] != 0) {
            fn_493d10(obj, i);
        }
    }

    if (obj->field_AC == 0) {
        for (i = 0; i < 4; i++) {
            if (obj->field_50[i] != 0) {
                fn_493f30(obj, i, 0);
            }
            if (obj->field_60[i] != 0) {
                fn_493f30(obj, i, 1);
            }
        }
    }

    fn_493a40(obj, 0xD9);
}
