/*
 * probes/r_4213d0/READABLE.c -- Clean C reconstruction of 0x004213d0 (80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004213d0..0x00421420 (TU 12, GAME).
 * - Semantics: Calls fn_430720(); if nonzero, reads *g_4b5c58 and returns 10 when
 *   bit 0x00800000 is set, else 20 when bit 0x02000000 is set, else 30.
 *   If fn_430720() returns zero, returns 5 / 10 / 15 under the same bit tests.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

extern int __fastcall fn_430720(void);
extern int *g_4b5c58;

int __fastcall t_4213d0(void)
{
    int v;
    if (fn_430720()) {
        v = *g_4b5c58;
        if (v & 0x00800000) return 10;
        if (v & 0x02000000) return 20;
        return 30;
    }
    v = *g_4b5c58;
    if (v & 0x00800000) return 5;
    if (v & 0x02000000) return 10;
    return 15;
}
