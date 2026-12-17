/*
 * probes/r_41e620/READABLE.c -- Clean C reconstruction of 0x0041e620
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041e620..0x0041e6de (190 B code, 192 B span incl. padding).
 * - Semantics: Given an entity (ecx, this) and a param struct (edx), checks a flag bit
 *   (param->flags & 0x2000). If set, computes threshold = field_2b6 + field_2b8 + 100,
 *   samples entity Y via fn_40c380(self, self->field_60, out) and adjusts field_2a8 by
 *   -(out[1] >> 4). If flags294 & 0x1000 and threshold <= param->val6 <= adjusted,
 *   calls fn_40ec70(self, 0). Repeats sampling with field_4c; if in range returns 1
 *   (calling fn_40ec70 first when flags294 & 0x1000), else returns 0.
 * - Callees: fn_40c380 (__fastcall, ecx=this, edx=arg, stack=out ptr),
 *            fn_40ec70 (__fastcall, ecx=this, edx=0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B span, 0 differing, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Param {
    int flags;          /* +0x00 */
    short pad4;
    short val6;         /* +0x06 */
} Param;

typedef struct Entity {
    unsigned char pad0[0x4C];
    void *field_4c;             /* +0x4C */
    unsigned char pad50[0x10];
    void *field_60;             /* +0x60 */
    unsigned char pad64[0x230];
    int flags294;               /* +0x294 */
    unsigned char pad298[0x10];
    short field_2a8;            /* +0x2A8 */
    unsigned char pad2aa[0x0C];
    short field_2b6;            /* +0x2B6 */
    short field_2b8;            /* +0x2B8 */
} Entity;

extern void __fastcall fn_40c380(Entity *self, void *arg, int *out);
extern void __fastcall fn_40ec70(Entity *self, int arg);

int __fastcall t_41e620(Entity *self, Param *param)
{
    int out[4];
    int threshold;
    int val;
    int adjusted;

    if (!(param->flags & 0x2000))
        return 0;

    threshold = (int)self->field_2b6 + (int)self->field_2b8 + 100;
    adjusted = (int)self->field_2a8;
    fn_40c380(self, self->field_60, out);
    adjusted -= out[1] >> 4;

    if (self->flags294 & 0x1000) {
        val = (int)param->val6;
        if (threshold <= val && adjusted >= val) {
            fn_40ec70(self, 0);
        }
    }

    adjusted = (int)self->field_2a8;
    fn_40c380(self, self->field_4c, out);
    adjusted -= out[1] >> 4;
    val = (int)param->val6;

    if (threshold <= val && adjusted >= val) {
        if (self->flags294 & 0x1000)
            fn_40ec70(self, 0);
        return 1;
    }

    return 0;
}
