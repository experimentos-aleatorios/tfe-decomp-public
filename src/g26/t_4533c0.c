/*
 * probes/r_4533c0/READABLE.c -- Clean C reconstruction of 0x004533c0 (155 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004533c0..0x0045345b (TU 26, GAME).
 * - Semantics: Calls fn_453460(self), masks three globals at 0xa692d4/d8/dc
 *   with 0xFFF. Reads word at 0xa371dc; if it is 1, 2, or 0x83, copies the
 *   masked values and three more globals (0xa692c4/c8/cc, cc negated) into
 *   fields of the object pointed to by self. Finally calls fn_458c40(0xF0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern void __fastcall fn_453460(void *self);
extern void __fastcall fn_458c40(int arg);

extern unsigned int g_00a692d4;
extern unsigned int g_00a692d8;
extern unsigned int g_00a692dc;
extern unsigned short g_00a371dc;
extern unsigned short g_00a692c4;
extern unsigned short g_00a692c8;
extern unsigned int g_00a692cc;

typedef struct Obj533c0 {
    unsigned short w0;
    unsigned short w2;
    unsigned short w4;
    unsigned short pad6;
    unsigned short w8;
    unsigned short wa;
    unsigned short wc;
} Obj533c0;

void __fastcall t_4533c0(Obj533c0 *self)
{
    unsigned short v;

    fn_453460(self);

    g_00a692d4 &= 0xFFFu;
    g_00a692d8 &= 0xFFFu;
    g_00a692dc &= 0xFFFu;

    v = g_00a371dc;
    if (v == 1 || v == 2 || v == 0x83) {
        self->w8 = (unsigned short)g_00a692d4;
        self->wa = (unsigned short)g_00a692d8;
        self->wc = (unsigned short)g_00a692dc;
        self->w0 = g_00a692c4;
        self->w2 = g_00a692c8;
        self->w4 = (unsigned short)(-(int)g_00a692cc);
    }

    fn_458c40(0xF0);
}
