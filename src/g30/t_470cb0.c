/*
 * probes/r_470cb0/READABLE.c -- Clean C reconstruction of 0x00470cb0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470cb0 (66 B code / 80 B span, TU 30).
 * - Semantics: Draws a UI rectangle/frame using global object g_007a09bc.
 *   Calls fn_45e1f0 (__fastcall, 7 stack args) with bounds derived from
 *   object fields at +4/+8, then fn_45e470 (__fastcall, 4 stack args),
 *   returns 1.
 * - Globals/structs: g_007a09bc points to an object with int fields at +4, +8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (80/80 B span, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Obj470cb0 {
    unsigned char pad0[4];
    int field4;
    int field8;
} Obj470cb0;

extern Obj470cb0 *g_007a09bc;
extern void __fastcall fn_45e1f0(Obj470cb0 *a, Obj470cb0 *b, int p1, int p2, int p3, int p4, int p5, int p6, int p7);
extern void __fastcall fn_45e470(Obj470cb0 *a, int b, int p1, int p2, int p3, int p4);

int __fastcall t_470cb0(void)
{
    Obj470cb0 *obj;

    obj = g_007a09bc;
    fn_45e1f0(obj, obj, 0, 10, obj->field4 - 1, obj->field8 - 1, 0, 0, 0);
    obj = g_007a09bc;
    fn_45e470(obj, 0, obj->field8 - 10, obj->field4, obj->field8, 0);
    return 1;
}
