/*
 * probes/r_44e1b0/READABLE.c -- Clean C reconstruction of 0x0044e1b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044e1b0..0x0044e240 (TU 25, 134 B code / 144 B span).
 * - Semantics: Calls fn_44e240, clears 32-dword table at g_00a2d3e0, then fills
 *   two ranges in that table with 0x00400100 based on a flag at *g_004b5c58.
 *   If (*g_004b5c58 & 0x20000): a=0, b=0, count=10.
 *   Else: a=0x100, b=0x140, count=5.
 *   First range: g_00a2d3e0[((a/256)<<4) .. +count-1] = 0x00400100.
 *   Second range: g_00a2d3e0[(b/64)+16 .. +count-1] = 0x00400100.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern void __fastcall fn_44e240(void);
extern unsigned int g_00a2d3e0[32];
extern unsigned int *g_004b5c58;

void __fastcall t_44e1b0(void)
{
    int i;
    int a;
    int b;
    int count;

    fn_44e240();

    for (i = 0; i < 32; i++) {
        g_00a2d3e0[i] = 0;
    }

    if (*g_004b5c58 & 0x20000) {
        a = 0;
        b = 0;
        count = 10;
    } else {
        a = 0x100;
        b = 0x140;
        count = 5;
    }

    {
        int idx = (a / 256) * 16;
        for (i = 0; i < count; i++) {
            g_00a2d3e0[idx + i] = 0x00400100;
        }
    }

    {
        int idx = (b / 64) + 16;
        for (i = 0; i < count; i++) {
            g_00a2d3e0[idx + i] = 0x00400100;
        }
    }
}
