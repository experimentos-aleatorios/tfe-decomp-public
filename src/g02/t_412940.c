/*
 * probes/r_412940/cand.c -- Clean C reconstruction of 0x00412940 (99 B / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00412940..0x004129B0 (TU 2, 112 B span incl. alignment nops).
 * - Semantics: Iterates 7 slots; for each slot tests low bit of a flags byte
 *   (shifted right each iteration) from this+0x4B29D0. If set, dispatches to
 *   fn_00412c30 (slots 0-2) or fn_00412a60 (slots 3-6) with (slot, a2, a3,
 *   a4, 1, a5).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_412c30(int idx, int x, int y, int step, int abr, unsigned short clut);
extern void __fastcall fn_412a60(int idx, int x, int y, int step, int abr, unsigned short clut);

void __fastcall t_412940(void *this_, int a2, int a3, int a4, unsigned short a5)
{
    unsigned char flags;
    int i;

    flags = *((unsigned char *)this_ + 0x4B29D0);
    i = 0;
    do {
        if (flags & 1) {
            if (i < 3) {
                fn_412c30(i, a2, a3, a4, 1, a5);
            } else {
                fn_412a60(i, a2, a3, a4, 1, a5);
            }
        }
        flags >>= 1;
        i++;
    } while (i < 7);
}