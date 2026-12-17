/*
 * probes/r_472700/READABLE.c -- Clean C reconstruction of 0x00472700 (102 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472700 (TU 31, GAME), 102 B code / 112 B span.
 * - Semantics: Allocates a 0x2C-byte object via fn_45ec00, zeroes all 11 dwords
 *   with rep stos, stores it at self+0x578. If src is non-NULL, sets obj->field_14
 *   to &obj->data[0] and copies 4 ints from src. Sets obj->field_28 from
 *   g_00a86130, calls fn_4727b0(obj) and fn_472d50(self), returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (112/112 B, differing=0), lawcheck --strict-code CLEAN.
 */

typedef struct Obj2C {
    int pad[5];          /* 0x00..0x13 */
    void *field_14;      /* 0x14 */
    int data[4];         /* 0x18..0x27 */
    int field_28;        /* 0x28 */
} Obj2C; /* sizeof == 0x2C */

typedef struct This578 {
    char pad[0x578];
    Obj2C *obj;          /* 0x578 */
} This578;

extern int g_00a86130;
extern void *__fastcall fn_45ec00(int size);
extern void __fastcall fn_4727b0(Obj2C *obj);
extern void __fastcall fn_472d50(This578 *self);

int __fastcall t_472700(This578 *self, int *src)
{
    int g;
    Obj2C *obj;

    g = g_00a86130;
    obj = (Obj2C *)fn_45ec00(0x2C);
    self->obj = obj;
    {
        int *p = (int *)obj;
        int i;
        for (i = 0; i < 11; i++)
            p[i] = 0;
    }
    if (src) {
        int *dst = obj->data;
        obj->field_14 = dst;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    }
    obj->field_28 = g;
    fn_4727b0(obj);
    fn_472d50(self);
    return 1;
}
