/*
 * probes/r_477ff0/cand.c -- Clean C reconstruction of 0x00477ff0 (47 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477ff0..0x00478020 (TU 31, GAME).
 * - Semantics: Two small __fastcall helpers in one packed span.
 *   - 0x00477ff0: calls fn_47ecd0(g_007a0844, arg, 0) and returns 1.
 *   - 0x00478010: if arg != 0 calls fn_45ee00(arg), then returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

extern int g_007a0844;
extern void __fastcall fn_47ecd0(int a, void *b, int c);
extern void __fastcall fn_45ee00(void *self);

int __fastcall t_477ff0(void *arg)
{
    fn_47ecd0(g_007a0844, arg, 0);
    return 1;
}

int __fastcall t_478010(void *self)
{
    if (self != 0) {
        fn_45ee00(self);
    }
    return 1;
}
