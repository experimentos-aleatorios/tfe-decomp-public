/*
 * probes/r_42cf40/READABLE.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042cf40..0x0042cf54 (TU 14, GAME).
 * - Semantics: Zeroes the first short of each of 8 consecutive 4-byte slots in
 *   g_00a380a0 (range 0x00a380a0..0x00a380c0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 21/21 B code, 32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct { short v; short pad; } Slot4;

extern Slot4 g_00a380a0[8];

void __fastcall t_42cf40(void)
{
    Slot4 *p = g_00a380a0;
    Slot4 *end = g_00a380a0 + 8;
    do {
        p->v = 0;
        p++;
    } while ((int)p < (int)end);
}
