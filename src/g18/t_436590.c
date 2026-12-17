/*
 * probes/r_436590/READABLE.c -- Clean C reconstruction of 0x00436590 (114 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00436590..0x00436610 (TU 18).
 * - Semantics: Guarded one-shot init. Returns early if *g_004b5c58 has any of
 *   0x14042610 set, or if g_00a5c7b4 bit 2 is set, or if g_00a3719c is null.
 *   Otherwise saves g_00a3719c to g_00a2faa0, sets g_004c64a8=0x22, copies
 *   0x10 bytes into g_004b5948 via fn_4423d0, ORs 0x20000010 into *g_004b5c58,
 *   sets g_004c64a4=8, calls fn_436530, copies g_004c6538 to g_00a68ffc, and
 *   stores fn_45e8a0() result in g_00a5c7e4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned int *g_004b5c58;
extern unsigned char g_00a5c7b4;
extern int g_00a3719c;
extern int g_00a2faa0;
extern int g_004c64a8;
extern unsigned char g_004b5948[];
extern int g_004c64a4;
extern int g_004c6538;
extern int g_00a68ffc;
extern int g_00a5c7e4;

extern void __fastcall fn_4423d0(void *dst, unsigned int size);
extern void __fastcall fn_436530(void);
extern int __fastcall fn_45e8a0(void);

void __fastcall t_436590(void)
{
    int v;

    if (*g_004b5c58 & 0x14042610u)
        return;
    if (g_00a5c7b4 & 4)
        return;

    v = g_00a3719c;
    if (v == 0)
        return;

    g_00a2faa0 = v;
    g_004c64a8 = 0x22;
    fn_4423d0(g_004b5948, 0x10u);
    *g_004b5c58 |= 0x20000010u;
    g_004c64a4 = 8;
    fn_436530();
    g_00a68ffc = g_004c6538;
    g_00a5c7e4 = fn_45e8a0();
}
