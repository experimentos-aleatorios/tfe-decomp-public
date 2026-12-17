/*
 * probes/r_470160/cand.c -- Candidate for 0x00470160 (103 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470160..0x004701d0 (TU 30).
 * - Semantics: Two cleanup/finalize routines in one span.
 *   t_470160: if g_7a083c set, run cleanup calls (fn_462200, fn_46fc30(g_7a0844),
 *   fn_47e1b0, fn_47e0f0) and clear it; if g_7a0840 set, call fn_47ea70() and
 *   return 0 if it returns 0, else clear g_7a0840 and return 1.
 *   t_4701b0: call fn_4794d0, fn_478f10, fn_47e130(0), return 1.
 * - Globals: g_007a083c, g_007a0840, g_007a0844.
 * EXTRA_FLAGS: /nologo /Gr /O2 /Gy- /c
 */

extern int g_007a083c;
extern int g_007a0840;
extern int g_007a0844;

extern void __fastcall fn_462200(void);
extern void __fastcall fn_46fc30(int arg);
extern void __fastcall fn_47e1b0(void);
extern void __fastcall fn_47e0f0(void);
extern int  __fastcall fn_47ea70(void);
extern void __fastcall fn_4794d0(void);
extern void __fastcall fn_478f10(void);
extern void __stdcall fn_47e130(int arg);

int __fastcall t_470160(void)
{
    if (g_007a083c) {
        fn_462200();
        fn_46fc30(g_007a0844);
        fn_47e1b0();
        fn_47e0f0();
        g_007a083c = 0;
    }

    if (g_007a0840) {
        if (fn_47ea70() == 0) {
            return 0;
        }
    }

    g_007a0840 = 0;
    return 1;
}

int __fastcall t_4701b0(void)
{
    fn_4794d0();
    fn_478f10();
    fn_47e130(0);
    return 1;
}
