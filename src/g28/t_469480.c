/*
 * probes/r_469480/cand.c -- Clean C reconstruction of 0x00469480 (155 B code / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469480..0x00469520 (TU 28, GAME).
 * - Semantics: __fastcall(r,g,b) stores g/b color bytes, converts r/g/b to
 *   floats scaled by g_004aa408, sets enable flag g_007bce58, writes RGB
 *   floats to primary triplet (5c/60/64) and mirrors to secondary (80/84/88)
 *   with G/B copied as raw words.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char g_0069e2ac;
extern unsigned char g_0069e2ae;
extern int g_007bce58;
extern float g_007bce5c;
extern float g_007bce60;
extern float g_007bce64;
extern float g_007bce80;
extern int g_007bce84;
extern int g_007bce88;
extern float g_004aa408;

void __fastcall t_469480(unsigned char r, unsigned char g, unsigned char b)
{
    float fr;

    g_0069e2ac = g;
    g_0069e2ae = b;

    fr = (float)(int)r * g_004aa408;
    g_007bce58 = 1;
    g_007bce5c = fr;
    g_007bce60 = (float)(int)g * g_004aa408;
    g_007bce64 = (float)(int)b * g_004aa408;
    g_007bce84 = *(int *)&g_007bce60;
    g_007bce88 = *(int *)&g_007bce64;
    g_007bce80 = fr;
}
