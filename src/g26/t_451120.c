/*
 * src/g26/t_451120.c -- Clean C reconstruction of 0x00451120
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00451120..0x00451270 (336 B span, TU 26, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

typedef struct Obj451120 { unsigned int flags; short f04; short f06; short f08; short f0a; } Obj451120;
typedef struct Ctx451120 { char pad[0x16]; short f16; char pad18[0x22]; short f3a; } Ctx451120;
extern void *__fastcall fn_445950(int key);
extern void __fastcall fn_4507e0(void *p);
extern void __fastcall fn_450820(Ctx451120 *ctx);
extern void __fastcall fn_450860(Ctx451120 *ctx);
extern void __fastcall fn_451020(Ctx451120 *ctx, int dir);
int __fastcall t_451120(Ctx451120 *ctx, Obj451120 *obj, int minv, int maxv)
{
    short n8 = (short)-obj->f08;
    short na = (short)-obj->f0a;
    short n6 = (short)-obj->f06;

    /* X-axis threshold: object mostly on screen, or window fully past it. */
    if (obj->flags & 0x4000u) {
        if (minv >= n8) {
            if (fn_445950(obj->f04) == 0 || maxv <= n8) {
                ctx->f16 = n8;
                ctx->f3a = n8;
                if (obj->flags & 0x80000000u) {
                    if (obj->flags & 0x40000000u) {
                        fn_450860(ctx);
                        return 1;
                    }
                    fn_450820(ctx);
                    return 1;
                }
                if (obj->flags & 0x40000000u) {
                    fn_4507e0(ctx);
                    return 1;
                }
                fn_451020(ctx, 0);
                return 1;
            }
        }
    }

    /* Y-axis threshold: window must fully cover the threshold. */
    if (obj->flags & 0x1000u) {
        if (minv >= na && maxv <= na) {
            ctx->f16 = na;
            ctx->f3a = na;
            if (obj->flags & 0x10000000u) {
                if (obj->flags & 0x08000000u) {
                    fn_450860(ctx);
                    return 1;
                }
                fn_450820(ctx);
                return 1;
            }
            if (obj->flags & 0x08000000u) {
                fn_4507e0(ctx);
                return 1;
            }
            fn_451020(ctx, 0);
            return 1;
        }
    }

    /* Z-axis threshold: window straddles the threshold. */
    if (obj->flags & 0x2000u) {
        if (minv <= n6 && maxv >= n6) {
            ctx->f16 = n6;
            ctx->f3a = n6;
            fn_451020(ctx, 1);
            return 1;
        }
    }

    return 0;
}
