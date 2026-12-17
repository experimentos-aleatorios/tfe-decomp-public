/*
 * probes/r_447ea0/READABLE.c -- Clean C reconstruction of 0x00447ea0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00447ea0..0x00447f10 (112 B, TU 24, GAME).
 * - Signature: int __fastcall t_447ea0(Ctx *ctx, Edx4 *edx,
 *                                      unsigned int *colorPtr, int dir);
 *   ctx/inner/obj live in ecx/edx registers (fastcall), colorPtr and dir are
 *   the two stack arguments (ret $0x8).
 * - Semantics: nudges the packed RGB word at *colorPtr by +0x040404 when
 *   dir != 0 and by -0x040404 when dir == 0. The 0xC0C0C0 word is the
 *   "stop" sentinel (dir != 0 path returns 0), and the dim end clamps at
 *   0x202020 (dir == 0 path returns 1); otherwise the original dir is
 *   returned. The colour word is only written back when it actually moved.
 * - Side effects: when ctx->inner->obj exists, obj->field_40 receives
 *   edx->field_4 and ctx->inner->field_44 receives
 *   (g_00a5c66a - 0x800) << 4; edx->field_4 is always advanced by 0x200.
 * - Globals: g_00a5c66a (extern short, VA 0x00a5c66a).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj {
    unsigned char pad0[0x40];
    short field_40;
} Obj;

typedef struct Inner {
    unsigned char pad0[4];
    Obj *obj;
    unsigned char pad8[0x3C];
    short field_44;
} Inner;

typedef struct Ctx {
    unsigned char pad0[4];
    Inner *inner;
} Ctx;

typedef struct Edx4 {
    unsigned char pad0[4];
    short field_4;
} Edx4;

extern short g_00a5c66a;

int __fastcall t_447ea0(Ctx *ctx, Edx4 *edx, unsigned int *colorPtr, int dir)
{
    Inner *inner;
    unsigned int color;
    int result;

    inner = ctx->inner;
    color = *colorPtr;
    result = dir;

    if (result != 0) {
        /* Brighten, unless the colour is the "stop" sentinel. */
        if (color == 0x00C0C0C0u) {
            result = 0;
        } else {
            color += 0x00040404u;
            *colorPtr = color;
        }
    } else {
        /* Dim, but never past the 0x202020 floor. */
        if ((int)color < 0x00202020) {
            result = 1;
        } else {
            color += 0xFFFBFBFCu;
            *colorPtr = color;
        }
    }

    if (inner->obj != 0) {
        inner->obj->field_40 = edx->field_4;
        ctx->inner->field_44 = (short)((g_00a5c66a - 0x800) << 4);
    }

    edx->field_4 = (short)(edx->field_4 + 0x200);
    return result;
}
