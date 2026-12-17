/*
 * probes/r_4425d0/READABLE.c -- Clean C reconstruction of 0x004425d0 (156 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004425d0..0x0044266c (TU 23, GAME), 156 B code / 160 B span.
 * - Semantics: Dispatches actions on object `b` based on `flags`, with context `a`.
 *   Returns early if *(int *)b == 0. Bit 0: fn_4424f0(b). Bit 1: fn_442f00(a,b).
 *   If g_004c64b4 == 0, tests bit 2 then bit 3 via fn_442dc0(b,4/8); on first
 *   success plays sound fn_42e740(g_00a37c96, 0x2666, 2, 0) and returns.
 *   Finally, if any of bits 0xFFC set, calls fn_442670(b, flags).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (160/156/160, differing=0, relocs=9),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

extern int g_004c64b4;
extern short g_00a37c96;

extern void __fastcall fn_4424f0(void *obj);
extern void __fastcall fn_442f00(void *a, void *b);
extern int __fastcall fn_442dc0(void *obj, int flag);
extern void __fastcall fn_42e740(int a, int b, int c, int d);
extern void __fastcall fn_442670(void *obj, unsigned int flags);

void __fastcall t_4425d0(void *a, void *b, unsigned int flags)
{
    if (*(int *)b == 0) {
        return;
    }

    if (flags & 1) {
        fn_4424f0(b);
    }
    if (flags & 2) {
        fn_442f00(a, b);
    }

    if (g_004c64b4 == 0) {
        if (flags & 4) {
            if (fn_442dc0(b, 4) != 0) {
                goto play_sound;
            }
        }
        if (g_004c64b4 == 0) {
            if (flags & 8) {
                if (fn_442dc0(b, 8) != 0) {
play_sound:
                    fn_42e740((int)g_00a37c96, 0x2666, 2, 0);
                    return;
                }
            }
        }
    }

    if (flags & 0xFFC) {
        fn_442670(b, flags);
    }
}
