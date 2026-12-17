/*
 * probes/r_434a90/READABLE.c -- Clean C reconstruction of 0x00434a90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434a90..0x00434ab9 (41 B code + 7 B align = 48 B span, TU 17).
 * - Semantics: Computes a scaled ratio (value * 100 / divisor). Reads two globals:
 *   a 16-bit divisor at 0x00a365da and a 16-bit value at 0x00a365d8. If divisor
 *   is zero, returns 100; otherwise returns (value * 100) / divisor via integer
 *   division (sign-extended 16-bit operands).
 * - Globals: g_00a365d8 (short, value), g_00a365da (short, divisor).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern short g_00a365d8;
extern short g_00a365da;

int __fastcall t_434a90(void)
{
    short divisor;

    divisor = g_00a365da;
    if (divisor == 0) {
        return 100;
    }
    return ((int)g_00a365d8 * 100) / (int)divisor;
}
