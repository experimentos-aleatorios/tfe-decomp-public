/*
 * probes/r_4637c0/READABLE.c -- Clean C reconstruction of 0x004637c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004637c0..0x004637e6 (38 B code, 48 B span; TU 28, GAME).
 * - Semantics: Computes (a * b * (c >> 3)) * 2 as a byte cost, subtracts it from
 *   g_005ea380->field_584, clamps to 0 if negative. Returns remaining budget.
 * - Globals: g_005ea380 points to a struct with an int field at +0x584.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct G5ea380 {
    char pad[0x584];
    int field_584;
} G5ea380;

extern G5ea380 *g_005ea380;

int __fastcall t_4637c0(int a, int b, int c)
{
    int val;

    val = (c >> 3) * b * a;
    val = val * 2;
    val = g_005ea380->field_584 - val;
    if (val < 0)
        val = 0;
    return val;
}
