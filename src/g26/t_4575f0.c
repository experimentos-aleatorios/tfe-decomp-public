/*
 * probes/r_4575f0/READABLE.c -- Clean C reconstruction of 0x004575f0 (107 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004575f0..0x0045765b (TU 26).
 * - Semantics: Tests point (x,y) against rectangle [0,0]x[w,h] and returns
 *   outcode flags: bit0 if x < 0, bit1 if x > w, bit2 if y < 0, bit3 if y > h.
 * - Globals: g_004aa280 is the 0.0f threshold constant.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

extern float g_004aa280;

int __stdcall t_4575f0(float x, float y, float w, float h)
{
    int flags;
    int r;

    if (x < g_004aa280)
        flags = 1;
    else if (x > w)
        flags = 2;
    else
        flags = 0;

    if (y < g_004aa280)
        r = 4;
    else if (y > h)
        r = 8;
    else
        r = 0;

    r = r | flags;
    return r;
}
