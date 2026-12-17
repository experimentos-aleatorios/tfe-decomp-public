/*
 * probes/r_4968d0/READABLE.c -- Clean C reconstruction of 0x004968d0 (92 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004968d0 (TU 101, GAME).
 * - Semantics: Performs two operations via helper calls on a context object.
 *   First calls fn_49d9b0(ctx->field_c, param2, 0); if it returns nonzero,
 *   sets obj->vtbl->field_14 = 0x40 and invokes obj's virtual method.
 *   Then calls fn_49e150(param1, 1, param3, ctx->field_c); if result differs
 *   from param3, sets obj->vtbl->field_14 = 0x3f and invokes obj's virtual method.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct ObjVtbl {
    void (__fastcall *func0)(void *self);
    char pad4[0x10];
    int field_14;
} ObjVtbl;

typedef struct Obj {
    ObjVtbl *vtbl;
} Obj;

typedef struct Ctx {
    char pad0[0x0c];
    void *field_c;
} Ctx;

extern int __cdecl fn_49d9b0(void *a, void *b, int c);
extern int __cdecl fn_49e150(void *a, int b, int c, void *d);

void __fastcall t_4968d0(Obj *obj, Ctx *ctx, void *param1, void *param2, int param3)
{
    if (fn_49d9b0(ctx->field_c, param2, 0) != 0) {
        obj->vtbl->field_14 = 0x40;
        obj->vtbl->func0(obj);
    }

    if (fn_49e150(param1, 1, param3, ctx->field_c) != param3) {
        obj->vtbl->field_14 = 0x3f;
        obj->vtbl->func0(obj);
    }
}
