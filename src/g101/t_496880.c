/*
 * probes/r_496880/READABLE.c -- Clean C reconstruction of 0x00496880
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496880..0x004968cf (TU 101, 79 B code / 80 B span).
 * - Semantics: Initializes object (obj) via context (ctx). Calls fn_4a04b0(ctx,obj);
 *   stores result at obj+0x0C. On failure, sets error 0x3E at (*ctx)+0x14,
 *   calls cdecl fn_49cb80((*ctx)+0x18, g_004c62d4, 0x50), then invokes
 *   vtable call (*(*ctx))(ctx) (__fastcall, ecx=ctx). Installs three vfunc
 *   pointers at obj+0/+4/+8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    void (*vfn0)(void);  /* 0x00 */
    void (*vfn4)(void);  /* 0x04 */
    void (*vfn8)(void);  /* 0x08 */
    void *field0C;       /* 0x0C */
} Obj;

typedef struct CtxInner {
    void (__fastcall *vfn0)(void *ctx); /* 0x00 - vtable slot 0 */
    char pad04[0x10];
    int errCode;        /* 0x14 */
    char buf18[1];      /* 0x18 */
} CtxInner;

typedef struct Ctx {
    CtxInner *inner;    /* 0x00 */
} Ctx;

extern void *__fastcall fn_4a04b0(Ctx *ctx, Obj *obj);
extern void __cdecl fn_49cb80(void *dst, const char *src, int len);
extern const char g_004c62d4[];
extern void fn_4968d0(void);
extern void fn_496930(void);
extern void fn_496990(void);

void __fastcall t_496880(Ctx *ctx, Obj *obj, int unused)
{
    void *r;

    (void)unused;
    r = fn_4a04b0(ctx, obj);
    obj->field0C = r;
    if (r == 0) {
        ctx->inner->errCode = 0x3e;
        fn_49cb80(ctx->inner->buf18, g_004c62d4, 0x50);
        ctx->inner->vfn0(ctx);
    }
    obj->vfn0 = fn_4968d0;
    obj->vfn4 = fn_496930;
    obj->vfn8 = fn_496990;
}
