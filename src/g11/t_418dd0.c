/*
 * probes/r_418dd0/READABLE.c -- Clean C reconstruction of 0x00418dd0 (38 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00418dd0..0x00418e00 (TU 11, leaf).
 * - Semantics: Reads byte at 0x004c63e0, uses it as index into table at 0x004b29e8,
 *   increments the low byte of 0x004c63e0, returns the table byte duplicated in both
 *   high and low bytes of eax (v << 8 | v).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_004c63e0;
extern unsigned char g_004b29e8[256];

int __fastcall t_418dd0(void)
{
    int idx;
    int v;
    idx = g_004c63e0;
    v = 0;
    idx &= 0xff;
    v = g_004b29e8[idx];
    ((unsigned char *)&g_004c63e0)[0]++;
    return (v << 8) | v;
}
