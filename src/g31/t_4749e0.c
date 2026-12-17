/*
 * probes/r_4749e0/cand.c -- Clean C reconstruction of 0x004749e0 + 0x00474aa0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004749e0..0x00474ab0 (205 B code / 208 B span, TU 31, GAME).
 * - Semantics:
 *   - t_4749e0: fixed-point packing helper. If mode (ecx) == 2 it forwards the
 *     three stack args scaled down by 4 (>> 2) to fn_4749b0 (0x004749b0).
 *     Otherwise fn_472450 (0x00472450) fills a scratch descriptor and three
 *     channel values are packed into one 32-bit word: each value is pre-scaled by
 *     (fracField - 8) bits (left shift when positive, arithmetic right when
 *     negative) and then shifted left by its integer-bit-count field; the three
 *     results are OR-ed together (a low, b middle, c high).
 *   - t_474aa0: returns GetTickCount() - g_007a122c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 without /Gy) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - Verification: screen.py + lawcheck --strict-code + verify.py --plant.
 */

typedef struct FxDesc474250 {
    int unk00;    /* 0x00 */
    int intA;     /* 0x04  final left shift, channel a */
    int fracA;    /* 0x08  pre-scale, channel a */
    int unk0c;    /* 0x0c */
    int intC;     /* 0x10  final left shift, channel c */
    int fracC;    /* 0x14  pre-scale, channel c */
    int unk18;    /* 0x18 */
    int intB;     /* 0x1c  final left shift, channel b */
    int fracB;    /* 0x20  pre-scale, channel b */
    int unk24[4]; /* 0x24 */
} FxDesc474250;   /* sizeof == 0x34 */

__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
extern int g_007a122c;

extern void __fastcall fn_472450(FxDesc474250 *desc, int mode);
extern int __fastcall fn_4749b0(void *self, int a, int b, int c);

int __fastcall t_4749e0(int mode, void *self, int a, int b, int c)
{
    FxDesc474250 d;
    int shift;
    int va, vb, vc;

    if (mode == 2)
        return fn_4749b0(self, a >> 2, b >> 2, c >> 2);

    fn_472450(&d, mode);

    shift = d.fracA - 8;
    if (shift > 0)
        va = a << shift;
    else
        va = a >> -shift;
    va <<= d.intA;

    shift = d.fracB - 8;
    if (shift > 0)
        vb = b << shift;
    else
        vb = b >> -shift;
    vb <<= d.intB;

    shift = d.fracC - 8;
    if (shift > 0)
        vc = c << shift;
    else
        vc = c >> -shift;
    vc <<= d.intC;

    return vc | vb | va;
}

unsigned long __fastcall t_474aa0(void)
{
    return GetTickCount() - g_007a122c;
}
