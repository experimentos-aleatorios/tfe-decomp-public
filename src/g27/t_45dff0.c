/*
 * probes/r_45dff0/READABLE.c -- Clean C reconstruction of 0x0045dff0 (102 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045dff0 (TU 27, GAME).
 * - Semantics: Dispatches to one of three handlers based on a format/depth field
 *   at offset 0x1C of the object in ECX. For value 8/16/32 it forwards four
 *   stack arguments to fn_45da50/fn_45dc30/fn_45de10 respectively; otherwise
 *   returns without calling.
 * - Calling convention: __fastcall (this in ECX, unused EDX), 4 stack args,
 *   callee-cleaned ret 0x10.
 * - Verification: screen.py RESULT: PASS, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj45dff0 {
    char pad[0x1c];
    int field_1c;
} Obj45dff0;

extern void __fastcall fn_45da50(Obj45dff0 *obj, int edx, int a, int b, int c, int d);
extern void __fastcall fn_45dc30(Obj45dff0 *obj, int edx, int a, int b, int c, int d);
extern void __fastcall fn_45de10(Obj45dff0 *obj, int edx, int a, int b, int c, int d);

void __fastcall t_45dff0(Obj45dff0 *obj, int edx, int a, int b, int c, int d)
{
    switch (obj->field_1c) {
    case 8:
        fn_45da50(obj, edx, a, b, c, d);
        break;
    case 16:
        fn_45dc30(obj, edx, a, b, c, d);
        break;
    case 32:
        fn_45de10(obj, edx, a, b, c, d);
        break;
    default:
        break;
    }
}
