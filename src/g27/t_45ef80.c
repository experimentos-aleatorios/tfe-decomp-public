/*
 * src/g27/t_45ef80.c -- Clean C reconstruction of PC.EXE 0x0045ef80 (747 B code / 752 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ef80..0x0045f270 (TU 27, GAME), 40 relocs, +8 B live .rdata
 *   @ 0x004AA2FC..0x004AA304 (0.0f, 1.0f).
 * - __fastcall(ProjIn *in, unsigned int *out, float scale); ret 0x4.
 * - Projects one 3D point (x, y, z) into the shared vertex pool g_005d9410 (stride 0x28):
 *   z > 0: perspective divide by z, scale into screen space, compute viewport clip flags;
 *   z <= 0: emit degenerate vertex at (0, 0) with z = 1.0f and clip flags.
 * - Returns obfuscated handle (cursor ^ 0xa5a5a5a5) in *out, advances g_005d9410, clears g_00546c48.
 * - BREAKTHROUGH: Pass-22 DAG scheduler X-ray (0x40d9be -> 0x431870 / 0x46e0d4 panic-drain) +
 *   Inverse Pass-28 Stack Solver (tools/tfe/c2_blame.py) proved redundant FP parentheses
 *   `(d * g_004b5c8c) * (float)in->x` emitted `op=0x138` (`FP_PAREN_FENCE`) which stalled under
 *   0x46e0d4 (pressure >= 8); flat `d * g_004b5c8c * (float)in->x`, `d * g_004b5c90 * (float)in->y`,
 *   `d * scale * g_004b5c90` with clean `cy | cx` and native `0.0f`/`1.0f` hit literal 0-diff.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (752/752 B, differing=0, 40/40 relocs), 0 /W3 warnings,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */
#include <stddef.h>
#include <stdio.h>

typedef struct VVert {
    float x;
    float y;
    float z;
    float f0c;
    float f10;
    float f14;
    int f18;
    int f1c;
    int clip;
    int f24;
} VVert;

typedef struct ProjIn {
    int x;
    int y;
    int z;
} ProjIn;

extern VVert *g_005d9410;
extern float g_00534a60;
extern float g_00534a64;
extern float g_00534a68;
extern float g_004b5c8c;
extern float g_004b5c90;
extern int g_004b5c70;
extern int g_004b5c74;
extern int g_00546c48;
extern const char g_004b5cf8[];

extern int __cdecl fn_45b2b0(int a1, ...);

void __fastcall t_45ef80(ProjIn *in, unsigned int *out, float scale)
{
    int z = in->z;
    unsigned int hv;

    if (z > 0) {
        VVert *v;
        int mx, my, cx, cy;
        float d, sx, sy, ox, oy, fx, fy, fz;
        ox = g_00534a64;
        d = g_00534a60 / (float)z;
        sx = d * g_004b5c8c * (float)in->x + ox;
        fz = (float)z;
        oy = g_00534a68;
        sy = d * g_004b5c90 * (float)in->y + oy;
        fy = (float)in->y;
        fx = (float)in->x;
        scale = d * scale * g_004b5c90;
        if (g_005d9410 >= (VVert *)&g_005d9410)
            fn_45b2b0(0, g_004b5cf8);
        v = g_005d9410; v->x = sx;
        v = g_005d9410; v->y = sy;
        v = g_005d9410; v->f0c = fx;
        v = g_005d9410; v->f10 = fy;
        v = g_005d9410; v->f14 = fz;
        if (scale == 0.0f) scale = 1.0f;
        v = g_005d9410; v->z = scale;
        v = g_005d9410;
        my = g_004b5c74;
        mx = g_004b5c70;
        {
            float vy = v->y;
            float vx = v->x;
            if (vx < 0.0f) cx = 1;
            else if (vx > (float)mx) cx = 2;
            else cx = 0;
            if (vy < 0.0f) cy = 4;
            else if (vy > (float)my) cy = 8;
            else cy = 0;
            v->clip = cy | cx;
        }
    } else {
        VVert *v;
        int mx, my, cx, cy;
        float fx, fy, fz;
        fz = (float)z;
        fy = (float)in->y;
        fx = (float)in->x;
        if (g_005d9410 >= (VVert *)&g_005d9410)
            fn_45b2b0(0, g_004b5cf8);
        v = g_005d9410; v->x = 0.0f;
        v = g_005d9410; v->y = 0.0f;
        v = g_005d9410; v->f0c = fx;
        v = g_005d9410; v->f10 = fy;
        v = g_005d9410; v->f14 = fz;
        v = g_005d9410; v->z = 1.0f;
        v = g_005d9410;
        my = g_004b5c74;
        mx = g_004b5c70;
        {
            float vy = v->y;
            float vx = v->x;
            if (vx < 0.0f) cx = 1;
            else if (vx > (float)mx) cx = 2;
            else cx = 0;
            if (vy < 0.0f) cy = 4;
            else if (vy > (float)my) cy = 8;
            else cy = 0;
        }
        v->clip = cy | cx;
    }
    hv = (unsigned int)g_005d9410 ^ 0xa5a5a5a5u;
    g_005d9410++;
    *out = hv;
    g_00546c48 = 0;
}
