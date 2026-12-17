/*
 * PORT NOTES:
 * - PC.EXE @ 0x004513a0 (218 B code / 224 B span, TU 26, __fastcall).
 * - Adjusts actor position by velocity deltas (f24/f28 from f14/f18),
 *   computes collision probe point, calls fn_41d090. On hit, calls
 *   fn_451120 with (ediv, ebpv). On miss, updates f3a/f26/f16 and
 *   tries fn_4412f0; on hit calls fn_451120 with (minv, ebpv), else
 *   clears f02.
 */

#include <stddef.h>

typedef struct Vec3s {
    short x;
    short y;
    short z;
} Vec3s;

typedef struct Ctx {
    short f00;
    short f02;
    char pad04[0x10];
    short f14;
    short f16;
    short f18;
    char pad1a[0xa];
    short f24;
    short f26;
    short f28;
    char pad2a[0xe];
    short f38;
    short f3a;
} Ctx;

typedef struct Obj451120 {
    unsigned int flags;
    short f04;
    short f06;
    short f08;
    short f0a;
    short pad0c;
    short pad0e;
} Obj451120;

extern int __fastcall fn_41d090(Vec3s *a, Obj451120 *b, int c, int d, int e);
extern int __fastcall fn_4412f0(int a, int b, int c, void *d);
extern int __fastcall fn_451120(Ctx *ctx, Obj451120 *obj, int minv, int maxv);

void __fastcall t_4513a0(Ctx *ctx)
{
    Vec3s v;
    Obj451120 obj;
    int minv;
    int ebxv;
    int ediv;
    int ebpv;
    int tmp;

    tmp = (int)ctx->f38;
    ebxv = (int)ctx->f26;
    ediv = (int)ctx->f16;
    ctx->f14 = (short)(ctx->f14 - ctx->f24);
    ctx->f18 = (short)(ctx->f18 - ctx->f28);
    ebpv = (int)ctx->f3a;
    tmp = tmp >> 2;
    ebxv = ebxv - tmp;
    ediv = ediv - ebxv;

    v.x = (short)(-(int)ctx->f14);
    v.z = ctx->f18;
    v.y = (short)(ediv - 16);
    minv = ediv - 16;
    ebpv = ebpv - 16;

    if (fn_41d090(&v, &obj, 0x32, 0x28000, 0x640) != 0) {
        fn_451120(ctx, &obj, ediv, ebpv);
        return;
    }

    ctx->f3a = ctx->f16;
    ctx->f26 = (short)ebxv;
    ctx->f16 = (short)ediv;

    if (fn_4412f0(0, (int)v.x, (int)v.z, &obj) != 0) {
        fn_451120(ctx, &obj, minv, ebpv);
        return;
    }

    ctx->f02 = 0;
}
