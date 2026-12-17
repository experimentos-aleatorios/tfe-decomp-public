/*
 * READABLE.c -- Clean C reconstruction of PC.EXE @ 0x00410eb0 (173 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: TU 0, fastcall function with ECX=object, EDX=first index, stack args
 *   second index and heading delta; returns the selected object pointer (or NULL).
 * - Semantics: requires both slot indices to be non-NULL; obtains their world-space
 *   positions with fn_40c380, forms angle = (short)fn_41ad00(obj) + delta, then
 *   compares projected depths sin(angle)*x - cos(angle)*z. The slot with the
 *   larger projected depth is returned (idx2 wins ties toward idx1).
 * - Data: Obj410eb0 is an opaque object whose slot array starts at offset 0x30;
 *   Vec3 has a 4th padding word to match the callee's output stride.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Vec3 {
    int x;
    int y;
    int z;
    int w;
} Vec3;

typedef struct Obj410eb0 {
    char pad0[0x30];
    void *slots[1];
} Obj410eb0;

extern void __fastcall fn_40c380(Obj410eb0 *obj, void *item, Vec3 *out);
extern short __fastcall fn_41ad00(Obj410eb0 *obj);
extern short __fastcall fn_40d010(int angle);
extern short __fastcall fn_40cff0(int angle);

void *__fastcall t_410eb0(Obj410eb0 *obj, int idx1, int idx2, int delta)
{
    Vec3 v2;
    Vec3 v1;
    int angle;
    int s, c;
    int score1, score2;

    if (obj->slots[idx1] == 0 || obj->slots[idx2] == 0)
        return 0;

    fn_40c380(obj, obj->slots[idx2], &v2);
    fn_40c380(obj, obj->slots[idx1], &v1);

    angle = (short)fn_41ad00(obj) + delta;
    s = (short)fn_40d010(angle);
    c = (short)fn_40cff0(angle);

    score1 = s * v1.x - c * v1.z;
    score2 = s * v2.x - c * v2.z;
    if (score1 > score2)
        return obj->slots[idx2];
    return obj->slots[idx1];
}
