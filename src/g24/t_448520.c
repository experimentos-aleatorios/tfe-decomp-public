/*
 * probes/r_448520/READABLE.c -- Clean C reconstruction of 0x00448520 (97 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00448520..0x00448581 (TU 24, 97 B code, 112 B span).
 * - Semantics: Given an entity-like object and an index, if index is in
 *   [0x28, 0x34) it performs one of two actions depending on arg8:
 *   - nonzero: fn_42e5f0(obj, g_00a37cd8[index]) (fastcall ecx=obj, edx=val)
 *   - zero:    fn_42e740(g_00a37cf0[index], 0x2666, 1, obj)
 *              (fastcall ecx=val, edx=0x2666, stack: 1, obj)
 *   Then, if obj->flags (+0x28) has 0x04000000 set, clears it and calls
 *   fn_418ae0(obj, 0x25, 0).
 * - Calling convention: __fastcall (ecx=obj, edx=index), 3rd arg on stack
 *   (ret 0x4 => 3 args total).
 * - Globals: g_00a37cd8/g_00a37cf0 are short tables indexed by the index.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj448520 {
    unsigned char pad0[0x28];
    unsigned int flags; /* +0x28 */
} Obj448520;

extern short g_00a37cd8[];
extern short g_00a37cf0[];
extern void __fastcall fn_42e5f0(Obj448520 *obj, int val);
extern void __fastcall fn_42e740(int val, int a2, int a3, Obj448520 *obj);
extern void __fastcall fn_418ae0(Obj448520 *obj, int a2, int a3);

void __fastcall t_448520(Obj448520 *obj, int index, int arg8)
{
    int idx = index;

    if (idx >= 0x28 && idx < 0x34) {
        if (arg8) {
            fn_42e5f0(obj, g_00a37cd8[idx]);
        } else {
            fn_42e740(g_00a37cf0[idx], 0x2666, 1, obj);
        }
    }

    if (obj->flags & 0x04000000) {
        obj->flags &= ~0x04000000u;
        fn_418ae0(obj, 0x25, 0);
    }
}
