/*
 * probes/r_458b80/cand.c
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458b80 (TU 26, GAME).
 * - __fastcall no-arg / void, FPO frame 0x8, 2 ret exits.
 * - Computes screen scaling from g_004b5c68 and publishes scaled
 *   dimensions/scale through globals. If width (g_00535854) == 320,
 *   uses extra scale chain like sibling t_458ac0.
 * - BREAKTHROUGH: keep scale as float in x87 across __ftol calls;
 *   unsigned g_004b5c68 produces fild qword; interleaved g_00535854
 *   fild comes from using it in first multiply expression.
 */
extern unsigned int g_004b5c68;
extern int g_00535854;
extern int g_00535850;
extern int g_00534a70;
extern int g_00534a74;
extern float g_00534a64;
extern float g_00534a68;
extern float g_004b5c90;
extern float g_004b5c8c;
extern const float g_004aa2c8;
extern const float g_004aa2cc;
extern const float g_004aa2d0;

void __fastcall t_458b80(void)
{
    float scale;
    int r;

    scale = (float)g_004b5c68 * g_004aa2c8;

    r = (int)(g_00535854 * scale);
    g_00534a70 = r;
    g_00534a64 = (float)r;

    r = (int)(g_00535850 * scale);
    g_004b5c90 = scale;
    g_00534a74 = r;
    g_00534a68 = (float)r;

    if (g_00535854 == 0x140) {
        r = (int)(scale * g_004aa2cc);
        g_00534a70 = r;
        g_004b5c8c = scale * g_004aa2d0;
        g_00534a64 = (float)r;
    } else {
        g_004b5c8c = scale;
    }
}
