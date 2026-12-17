/*
 * probes/r_449000/cand.c -- Clean C reconstruction of 0x00449000 (138 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00449000..0x00449090 (TU 24, 138 B code / 144 B span).
 * - Semantics: __fastcall method on `self` (ecx). If fn_410f90(self) returns
 *   nonzero and self->obj (+0x24) is set, dispatches based on flag 0x20 in
 *   self->flags294 (+0x294): if set, calls fn_40d030(obj, obj->byte2 - 1)
 *   then fn_40d350(self, self->field270, 0, 0); if clear, computes
 *   val = ((field334 - field324) * obj->byte5) / 100 and, if nonzero,
 *   val = val % obj->arrC[obj->byte2 - 1], then calls
 *   fn_40fce0(self, val, 0x1f00, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj24 {
    unsigned char pad0[2];
    unsigned char byte2;
    unsigned char pad3[2];
    unsigned char byte5;
    unsigned char pad6[6];
    short *arrC;                /* +0x0C */
} Obj24;

typedef struct This449000 {
    unsigned char pad0[0x24];
    Obj24 *obj;                 /* +0x24 */
    unsigned char pad28[0x248];
    int field270;               /* +0x270 */
    unsigned char pad274[0x20];
    unsigned int flags294;      /* +0x294 */
    unsigned char pad298[0x8C];
    int field324;               /* +0x324 */
    unsigned char pad328[0xC];
    int field334;               /* +0x334 */
} This449000;

extern int __fastcall fn_410f90(This449000 *self);
extern void __fastcall fn_40d030(Obj24 *obj, int idx);
extern void __fastcall fn_40d350(This449000 *self, int a, int b, int c);
extern void __fastcall fn_40fce0(This449000 *self, int a, int b, int c);

void __fastcall t_449000(This449000 *self)
{
    Obj24 *obj;
    int val;

    if (!fn_410f90(self))
        return;

    obj = self->obj;
    if (!obj)
        return;

    if (self->flags294 & 0x20) {
        fn_40d030(obj, (unsigned char)obj->byte2 - 1);
        fn_40d350(self, self->field270, 0, 0);
        return;
    }

    val = ((self->field334 - self->field324) * (unsigned char)obj->byte5) / 100;
    if (val != 0) {
        val = val % (unsigned short)obj->arrC[(unsigned char)obj->byte2 - 1];
    }

    fn_40fce0(self, val, 0x1f00, 0);
}
