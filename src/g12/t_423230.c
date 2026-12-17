/*
 * probes/r_423230/cand.c -- Clean C reconstruction of 0x00423230
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423230..0x004232a5 (117 B code / 128 B span, TU 12).
 * - Semantics: Initializes an effect/object struct from a source triple and
 *   stack args when global g_00a319c0 is non-null; fills type/coords/flags,
 *   queries random bit and object height.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Src423230 {
    short x;
    short y;
    short z;
} Src423230;

typedef struct Obj10 {
    char pad0[4];
    void *obj;
} Obj10;

typedef struct Dst423230 {
    short type;         /* 0x00 */
    short field_02;
    short rndBit;       /* 0x04 */
    char pad06[0x0A];
    Obj10 *field_10;    /* 0x10 */
    short x;            /* 0x14 */
    short y;            /* 0x16 */
    short z;            /* 0x18 */
    char pad1A[0x12];
    short s2c;          /* 0x2c */
    short s2e;          /* 0x2e */
    short s30;          /* 0x30 */
    char pad32[4];
    short height;       /* 0x36 */
    short field_38;     /* 0x38 */
    char pad3A[2];
    short field_3c;     /* 0x3c */
    char pad3E[2];
    int field_40;       /* 0x40 */
    int field_44;       /* 0x44 */
} Dst423230;

extern void *g_00a319c0;
extern int __fastcall fn_418dd0(void);
extern short __fastcall fn_44f5c0(void *obj);

void __fastcall t_423230(Src423230 *src, Dst423230 *dst, int arg3, int arg4)
{
    dst->field_10 = (Obj10 *)g_00a319c0;
    if (g_00a319c0 != 0) {
        short a4;
        short z;

        dst->type = 8;
        dst->x = src->x;
        dst->y = src->y;
        a4 = (short)arg4;
        z = src->z;
        dst->field_44 = arg3;
        dst->z = z;
        dst->s2c = a4;
        dst->s2e = a4;
        dst->s30 = a4;
        dst->field_40 = 0;
        dst->field_38 = 0;
        dst->rndBit = (short)(fn_418dd0() & 1);
        dst->field_3c = 3;
        dst->height = fn_44f5c0(dst->field_10->obj);
    }
}
