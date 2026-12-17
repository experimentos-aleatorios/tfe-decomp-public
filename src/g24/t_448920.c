/*
 * probes/r_448920/cand.c -- Clean C reconstruction of 0x00448920 (168 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00448920..0x004489c8 (TU 24, 168 B code / 176 B span).
 * - Semantics: If self->child and self->child->sub exist, clears flag 0x01000000
 *   on self, resets sub timing fields (8/C/10) to param and sub->field_1c to 0.
 *   Clears flag 0x10000000. If flag 0x80000 is set and sub->desc exists,
 *   computes adjustment:
 *     val = desc->table[desc->index - 1] - 1 (unsigned short)
 *     adj = (val / ((fn_418d80() & 0x3F) + 1)) * 100 / desc->divisor
 *   subtracts adj from param and stores to sub 8/C/10. Calls fn_410e50(self).
 * - __fastcall: ecx=self, edx=param.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Desc {
    unsigned char pad0[2];
    unsigned char index;      /* +0x02 */
    unsigned char pad3[2];
    unsigned char divisor;    /* +0x05 */
    unsigned char pad6[6];
    short *table;             /* +0x0C */
} Desc;

typedef struct SubObj {
    unsigned char pad0[4];
    Desc *desc;               /* +0x04 */
    int field_8;              /* +0x08 */
    int field_c;              /* +0x0C */
    int field_10;             /* +0x10 */
    unsigned char pad14[8];
    short field_1c;           /* +0x1C */
} SubObj;

typedef struct ObjChild {
    unsigned char pad0[8];
    SubObj *sub;              /* +0x08 */
} ObjChild;

typedef struct Obj {
    ObjChild *child;          /* +0x00 */
    unsigned char pad4[0x24];
    unsigned int flags;       /* +0x28 */
} Obj;

extern int __fastcall fn_418d80(void);
extern void __fastcall fn_410e50(Obj *self, int param);

void __fastcall t_448920(Obj *self, int param)
{
    ObjChild *child;
    SubObj *sub;
    unsigned int flags;

    child = self->child;
    if (child == 0)
        return;

    sub = child->sub;
    if (sub == 0)
        return;

    self->flags &= ~0x01000000u;

    sub->field_1c = 0;
    sub->field_10 = param;
    sub->field_c = param;
    sub->field_8 = param;

    self->flags &= ~0x10000000u;

    if (self->flags & 0x80000u) {
        Desc *desc = sub->desc;
        if (desc != 0) {
            int val;
            int adjusted;

            val = ((unsigned short *)desc->table)[desc->index - 1];
            val = val - 1;
            val = val / ((fn_418d80() & 0x3F) + 1);
            val = val * 100 / (unsigned char)desc->divisor;
            adjusted = param - val;
            sub->field_10 = adjusted;
            sub->field_c = adjusted;
            sub->field_8 = adjusted;
        }
    }

    fn_410e50(self, param);
}