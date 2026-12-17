/*
 * src/g00/t_40a2e0.c -- Clean C reconstruction of 0x0040a2e0 (87 B + 9 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a2e0..0x0040a340 (TU 0, GAME).
 * - Semantics: Calls fn_410eb0(obj, 0x1e, 0x1d, 0) (__fastcall, edx=0x1e, stack args 0x1d/0);
 *   on success stores result into obj+0x1f0, sets obj+0x1f4 = obj+0xa8, and if result equals
 *   obj+0xa8 substitutes obj+0xa4. Then, if obj+0x304 is 0x08 or 0x04, and obj+0x1f4 nonzero,
 *   copies obj+0x1f4 into obj+0x1e8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Entity_40a2e0 {
    unsigned char pad_00[0xa4];
    int field_a4;
    int field_a8;
    unsigned char pad_ac[0x1e8 - 0xac];
    int field_1e8;
    int field_1ec;
    int field_1f0;
    int field_1f4;
    unsigned char pad_1f8[0x304 - 0x1f8];
    unsigned char field_304;
} Entity_40a2e0;

extern int __fastcall fn_410eb0(Entity_40a2e0 *a, int b, int c, int d);

void __fastcall t_40a2e0(Entity_40a2e0 *obj)
{
    int r = fn_410eb0(obj, 0x1e, 0x1d, 0);
    if (r != 0) {
        int a8 = obj->field_a8;
        obj->field_1f0 = r;
        obj->field_1f4 = a8;
        if (r == a8) {
            obj->field_1f4 = obj->field_a4;
        }
        if (obj->field_304 == 8 || obj->field_304 == 4) {
            int v = obj->field_1f4;
            if (v != 0) {
                obj->field_1e8 = v;
            }
        }
    }
}
