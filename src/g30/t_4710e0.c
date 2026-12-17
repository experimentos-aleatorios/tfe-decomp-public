/*
 * probes/r_4710e0/READABLE.c -- Clean C reconstruction of 0x004710e0 (127 B code / 128 B span, TU 30)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004710e0..0x00471160 (127 B code / 128 B span, TU 30, GAME).
 * - Semantics: Stream/cursor seek on Obj4710e0 (mode 0 = SEEK_SET, mode 2 = SEEK_END,
 *   mode 1 = SEEK_CUR); returns new relative offset (`field_4 - inner->field_78`) or -1
 *   on invalid handle/range.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B exact match, 0 differing bytes, 0 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Inner4710e0 {
    unsigned char pad0[0x78];
    int field_78;
    unsigned char pad7C[0x7C];
    int field_F8;
} Inner4710e0;

typedef struct Obj4710e0 {
    int type;
    int field_4;
    int field_8;
    Inner4710e0 *inner;
} Obj4710e0;

int __fastcall t_4710e0(Obj4710e0 *obj, int value, int mode)
{
    Inner4710e0 *inner;

    if (obj == 0 || obj->type != 1)
        return -1;

    inner = obj->inner;

    if (mode == 0) {
        if (value < 0 || value >= obj->field_8)
            return -1;
        value += inner->field_78;
    } else if (mode == 2) {
        if (value < 0 || value >= obj->field_8)
            return -1;
        value = inner->field_F8 - value;
    } else if (mode == 1) {
        value += obj->field_4;
        if (value < inner->field_78 || value >= inner->field_F8)
            return -1;
    } else {
        return -1;
    }

    obj->field_4 = value;
    return value - inner->field_78;
}
