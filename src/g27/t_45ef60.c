/*
 * probes/r_45ef60/cand.c -- clean draft for 0x0045ef60
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ef60..0x0045ef80 (27 B code / 32 B span).
 * - TU 27, GAME. Multi-function packed span: t_45ef60, t_45ef70.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - t_45ef60: jmp to t_45ef70 (ILT-like thunk in packed span).
 * - t_45ef70: sets g_005d9410 = g_00546c50.
 */

extern void *g_005d9410;
extern char g_00546c50[];

void __fastcall t_45ef60(void)
{
    extern void __fastcall t_45ef70(void);
    t_45ef70();
}

void __fastcall t_45ef70(void)
{
    g_005d9410 = g_00546c50;
}
