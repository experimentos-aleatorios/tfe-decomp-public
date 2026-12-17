/*
 * probes/r_45e8a0/cand.c -- Clean C reconstruction of 0x0045e8a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045e8a0 (t_45e8a0) + 0x0045e8b0 (t_45e8b0), TU 27.
 * - t_45e8a0: tail-call thunk to fn_474aa0.
 * - t_45e8b0: calls t_45e8a0, stores result in g_00546b3c.
 * - Multi-function packed span: define consecutively in same .c file.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

extern int __fastcall fn_474aa0(void);
extern int g_00546b3c;

int __fastcall t_45e8a0(void)
{
    return fn_474aa0();
}

void __fastcall t_45e8b0(void)
{
    g_00546b3c = t_45e8a0();
}
