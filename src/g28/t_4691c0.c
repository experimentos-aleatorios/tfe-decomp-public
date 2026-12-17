/*
 * probes/r_4691c0/cand.c -- Clean C reconstruction of 0x004691c0 (70 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004691c0..0x00469210 (TU 28, GAME).
 * - Semantics: two small routines packed in one 80-byte span.
 *   0x004691c0: if (g_006aebf8) { fn_47b870(); g_006aebf8 = 0; } return 1;
 *   0x004691e0: fn_47ba30(); if (g_00546ac8) fn_45d840(g_006aebe8); g_006aebe8 = 0; return 0;
 * - Globals: g_006aebf8 (int), g_00546ac8 (int), g_006aebe8 (int/pointer-sized value passed in ecx).
 * - Callees: fn_47b870(), fn_47ba30(), fn_45d840(ecx).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c /Gy-) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /c /Gy-
 */

extern int g_006aebf8;
extern int g_00546ac8;
extern int g_006aebe8;

extern void __fastcall fn_47b870(void);
extern void __fastcall fn_47ba30(void);
extern void __fastcall fn_45d840(int arg);

int __fastcall t_4691c0(void)
{
    if (g_006aebf8) {
        fn_47b870();
        g_006aebf8 = 0;
    }
    return 1;
}

int __fastcall t_4691e0(void)
{
    fn_47ba30();
    if (g_00546ac8) {
        fn_45d840(g_006aebe8);
    }
    g_006aebe8 = 0;
    return 0;
}
