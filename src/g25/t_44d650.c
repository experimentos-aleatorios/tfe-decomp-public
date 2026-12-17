/*
 * probes/r_44d650/READABLE.c -- Clean C reconstruction of 0x0044d650 (217 B code / 224 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d650..0x0044d730 (GAME / TU 25).
 * - __fastcall, ecx = this (an animation/actor object).
 * - Semantics: Tests flag bit 0x20 at +0x250 to choose one of two update paths:
 *     * Path A (bit 0x20 set): clears bits 0x20 and 0x1000 in flags250, clears
 *       bit 0x02000000 in flags294, calls fn_410d20/fn_410d50, renders via
 *       fn_44d580 with the +0x2e0/+0x2e4 halfword pair and 0x40/0x80 sizes,
 *       then if bit 0x200 remains in flags250, calls fn_409ca0 with a signed
 *       lookup from table g_004ae9b4 indexed by flags250 >> 30, and finally
 *       calls fn_4322a0(g_004c6560, obj, 1).
 *     * Path B (bit 0x20 clear): if bit 0x200 is set, clears it and bit
 *       0x02000000 in flags294, calls fn_410d20/fn_410d50, then renders via
 *       fn_44d580 with the +0x2e2/+0x2e6 halfword pair and 0x400/0x800 sizes.
 * - Globals: g_004ae9b4 (short lookup table), g_004c6560 (context pointer).
 * - Callees: fn_410d20, fn_410d50, fn_44d580, fn_409ca0, fn_4322a0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Obj44d650 {
    u8 pad0[0x250];
    u32 flags250;       /* 0x250 */
    u8 pad254[0x294 - 0x254];
    u32 flags294;       /* 0x294 */
    u8 pad298[0x2e0 - 0x298];
    u16 word2e0;        /* 0x2e0 */
    u16 word2e2;        /* 0x2e2 */
    u16 word2e4;        /* 0x2e4 */
    u16 word2e6;        /* 0x2e6 */
};

extern void __fastcall fn_410d20(void *obj);
extern void __fastcall fn_410d50(void *obj);
extern void __fastcall fn_44d580(void *obj, u32 a, u32 b, u32 c, u32 d);
extern void __fastcall fn_409ca0(void *obj, int val);
extern void __fastcall fn_4322a0(void *ctx, void *obj, int flag);

extern short g_004ae9b4[];
extern void *g_004c6560;

void __fastcall t_44d650(struct Obj44d650 *obj)
{
    u32 flags;
    u32 f294;

    flags = obj->flags250;
    if (flags & 0x20) {
        f294 = obj->flags294;
        obj->flags294 = f294 & 0xfdffffff;
        obj->flags250 = flags & 0xffffeedf;
        fn_410d20(obj);
        fn_410d50(obj);
        fn_44d580(obj, (u16)obj->word2e0, 0x40, (u16)obj->word2e4, 0x80);
        flags = obj->flags250;
        if (flags & 0x200) {
            fn_409ca0(obj, g_004ae9b4[flags >> 30]);
        }
        fn_4322a0(g_004c6560, obj, 1);
    } else {
        if (flags & 0x200) {
            f294 = obj->flags294;
            obj->flags294 = f294 & 0xfdffffff;
            obj->flags250 = flags & ~0x200u;
            fn_410d20(obj);
            fn_410d50(obj);
        }
        fn_44d580(obj, (u16)obj->word2e2, 0x400, (u16)obj->word2e6, 0x800);
    }
}
