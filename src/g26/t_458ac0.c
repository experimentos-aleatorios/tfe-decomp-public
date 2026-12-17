/*
 * probes/r_458ac0/cand.c -- Clean C reconstruction of 0x00458ac0 (189 B + 3 B nop = 192 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458ac0..0x00458b80 (TU 26, GAME).
 * - Semantics: computes screen scaling factors from width/height using the
 *   MSVC x87-to-int conversion helper at 0x0049cf90, then publishes the
 *   scaled dimensions and scale values through the listed globals.
 * - Inputs: width in ECX, height in EDX (__fastcall).
 * - Width 320 uses an extra scale chain; other widths just store the base scale.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int g_004b5c68;
extern float g_004aa2c8;
extern float g_004aa2cc;
extern float g_004aa2d0;

extern int g_00535854;
extern int g_00535850;
extern int g_00534a70;
extern float g_00534a64;
extern int g_00534a74;
extern float g_00534a68;
extern float g_004b5c90;
extern float g_004b5c8c;

extern int __cdecl fn_49cf90(double);

void __fastcall t_458ac0(int width, int height)
{
    int w = width;
    int h = height;
    float scale;
    int sw;
    int sh;
    int sw2;

    scale = (float)g_004b5c68 * (float)g_004aa2c8;

    g_00535854 = w;
    g_00535850 = h;

    sw = (int)(w * scale);
    g_00534a70 = sw;
    g_00534a64 = (float)sw;

    sh = (int)(h * scale);
    g_00534a74 = sh;
    g_00534a68 = (float)sh;
    g_004b5c90 = (float)scale;

    if (w == 320) {
        sw2 = (int)(scale * (float)g_004aa2cc);
        g_004b5c8c = scale * (float)g_004aa2d0;
        g_00534a70 = sw2;
        g_00534a64 = (float)sw2;
    } else {
        g_004b5c8c = scale;
    }
}
