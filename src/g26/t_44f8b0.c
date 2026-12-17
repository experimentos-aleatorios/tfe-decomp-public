/*
 * probes/r_44f8b0/cand.c -- Clean C reconstruction of 0x0044f8b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f8b0 (TU 26, GAME).
 * - Semantics: Interpolates three short position fields toward targets by
 *   arithmetic shift, masks six short fields to 0xFFF, and updates three
 *   fields via fn_44f870 calls. Stores final fn_44f870 result to +0x110.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 * - Callee: fn_44f870 (0x0044f870), __fastcall(ecx, edx, stack).
 */

typedef struct R44f8b0Obj {
    short cur0;             /* +0x00 */
    short cur1;             /* +0x02 */
    short cur2;             /* +0x04 */
    char  pad06[2];         /* +0x06 */
    short val8;             /* +0x08 */
    short valA;             /* +0x0a */
    short valC;             /* +0x0c */
    char  pad0E[2];         /* +0x0e */
    short val10;            /* +0x10 */
    short val12;            /* +0x12 */
    short val14;            /* +0x14 */
    char  pad16[2];         /* +0x16 */
    short tgt18;            /* +0x18 */
    short tgt1A;            /* +0x1a */
    short tgt1C;            /* +0x1c */
    char  pad1E[0x110 - 0x1E];
    int   field110;         /* +0x110 */
    int   field114;         /* +0x114 */
    char  pad118[0x130 - 0x118];
    int   field130;         /* +0x130 */
    int   shift134;         /* +0x134 */
} R44f8b0Obj;

extern int __fastcall fn_44f870(int a, int b, int c);

void __fastcall t_44f8b0(R44f8b0Obj *obj)
{
    int shift;
    int mask;

    shift = obj->shift134;

    obj->cur0 = (short)(obj->cur0 + ((obj->tgt18 - obj->cur0) >> shift));
    obj->cur1 = (short)(obj->cur1 + ((obj->tgt1A - obj->cur1) >> shift));
    obj->cur2 = (short)(obj->cur2 + ((obj->tgt1C - obj->cur2) >> shift));

    mask = 0xFFF;
    obj->val12 &= (short)mask;
    obj->val10 &= (short)mask;
    obj->val14 &= (short)mask;

    obj->valA = (short)fn_44f870(obj->val12, obj->valA, obj->field130);
    obj->val8 = (short)fn_44f870(obj->val10, obj->val8, obj->field130);
    obj->field110 = fn_44f870(obj->field114, obj->field110, obj->field130);

    obj->val8 &= (short)mask;
    obj->valA &= (short)mask;
    obj->valC &= (short)mask;
}
