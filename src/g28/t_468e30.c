/*
 * probes/r_468e30/cand.c -- Clean C reconstruction of 0x00468e30 (27 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00468e30..0x00468e50 (TU 28, GAME region).
 * - Multi-function packed span: t_468e30 at 0x468e30 (jmp thunk) and t_468e40 at 0x468e40.
 * - Semantics: t_468e40 sets global flag at 0x006aebe0 to 0 and returns;
 *   t_468e30 forwards to t_468e40.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 under wibo 1.2.0.
 */

extern int g_006aebe0;

void __fastcall t_468e30(void)
{
    extern void __fastcall t_468e40(void);
    t_468e40();
}

void __fastcall t_468e40(void)
{
    g_006aebe0 = 0;
}
