/*
 * src/g32/t_479eb0.c -- Clean C reconstruction of PC.EXE 0x00479eb0..0x0047a310 (1120 B span, TU 32)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00479eb0..0x0047a310 (TU 32, GAME), packed 2-function TU:
 *   t_479eb0 (0x00479eb0, 592 B) and t_47a100 (0x0047a100, 528 B); 1110 B code / 1120 B span,
 *   48 relocs; owns TU-32 .rdata constants 0x004aa5a0..0x004aa5a8 (0.0f, 1.0f, 8 B).
 * - Near-plane 3D edge clippers (textured t_479eb0 and untextured t_47a100): interpolate
 *   segment (a, b) to depth z = param, project to screen space (sx, sy) with viewport
 *   scale/center, compute perspective scale factor (clamping 0.0f -> 1.0f), allocate a
 *   vertex slot in the shared g_005d9410 pool, compute Cohen-Sutherland clip flags, and
 *   return the decoded pool vertex pointer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c)
 *   under wibo 1.2.0.
 * - Verification: screen.py PASS (1120/1120 B, differing=0, 48/48 relocs), 0 /W3 warnings,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */

typedef struct Vert {
    float x;
    float y;
    float scale;
    float wx;
    float wy;
    float wz;
    float u;
    float v;
    int flags;
    int pad24;
} Vert;

extern float g_004b5c8c;
extern float g_004b5c90;
extern int g_004b5c70;
extern int g_004b5c74;
extern const char g_004b5cf8[];
extern float g_00534a60;
extern float g_00534a64;
extern float g_00534a68;
extern Vert *g_005d9410;

extern int __cdecl fn_45b2b0(int a1, const char *a2);

Vert *__fastcall t_479eb0(Vert *a, Vert *b, float param)
{
    Vert *dst;
    Vert *res;
    float d, t, wx, wy, u, v_tex, q, sx, sy, clip;
    float bx, by, bu, bv, ox, oy, c0;
    int maxx, maxy, cx, cy;
    unsigned int h;

    switch (0) {
    case 0:
        d = (b->wz) - (a->wz);
    }
    t = (param - (a->wz)) / d;
    bx = a->wx;
    wx = ((b->wx) - (a->wx)) * t + bx;
    by = a->wy;
    wy = ((b->wy) - (a->wy)) * t + by;
    bu = a->u;
    u = ((b->u) - (a->u)) * t + bu;
    bv = a->v;
    v_tex = ((b->v) - (a->v)) * t + bv;
    q = g_00534a60 / param;
    ox = g_00534a64;
    sx = q * wx * g_004b5c8c + ox;
    oy = g_00534a68;
    sy = q * wy * g_004b5c90 + oy;
    switch (0) {
    case 0:
        c0 = (a->scale) / (g_00534a60 / (a->wz));
    }
    clip = c0 * q;

    if (g_005d9410 >= (Vert *)&g_005d9410) {
        fn_45b2b0(0, g_004b5cf8);
    }
    dst = g_005d9410; dst->x = sx;
    dst = g_005d9410; dst->y = sy;
    dst = g_005d9410; dst->wx = wx;
    dst = g_005d9410; dst->wy = wy;
    dst = g_005d9410; dst->wz = param;
    if (clip == 0.0f) {
        clip = 1.0f;
    }
    dst = g_005d9410; dst->scale = clip;
    dst = g_005d9410;
    maxy = g_004b5c74;
    maxx = g_004b5c70;
    {
        float py = dst->y;
        float px = dst->x;
        if (px < 0.0f) {
            cx = 1;
        } else if (px > (float)maxx) {
            cx = 2;
        } else {
            cx = 0;
        }
        if (py < 0.0f) {
            cy = 4;
        } else if (py > (float)maxy) {
            cy = 8;
        } else {
            cy = 0;
        }
        dst->flags = cy | cx;
    }

    h = (unsigned int)g_005d9410 ^ 0xa5a5a5a5u;
    g_005d9410++;
    res = (Vert *)(h ^ 0xa5a5a5a5u);
    res->u = u;
    res->v = v_tex;
    return res;
}

Vert *__fastcall t_47a100(Vert *a, Vert *b, float param)
{
    Vert *dst;
    float d, t, wx, wy, q, sx, sy, clip;
    float bx, by, ox, oy, c0;
    int maxx, maxy, cx, cy;
    unsigned int h;

    switch (0) {
    case 0:
        d = (b->wz) - (a->wz);
    }
    t = (param - (a->wz)) / d;
    bx = a->wx;
    wx = ((b->wx) - (a->wx)) * t + bx;
    by = a->wy;
    wy = ((b->wy) - (a->wy)) * t + by;
    q = g_00534a60 / param;
    ox = g_00534a64;
    sx = q * wx * g_004b5c8c + ox;
    oy = g_00534a68;
    sy = q * wy * g_004b5c90 + oy;
    switch (0) {
    case 0:
        c0 = (a->scale) / (g_00534a60 / (a->wz));
    }
    clip = c0 * q;

    if (g_005d9410 >= (Vert *)&g_005d9410) {
        fn_45b2b0(0, g_004b5cf8);
    }
    dst = g_005d9410; dst->x = sx;
    dst = g_005d9410; dst->y = sy;
    dst = g_005d9410; dst->wx = wx;
    dst = g_005d9410; dst->wy = wy;
    dst = g_005d9410; dst->wz = param;
    if (clip == 0.0f) {
        clip = 1.0f;
    }
    dst = g_005d9410; dst->scale = clip;
    dst = g_005d9410;
    maxy = g_004b5c74;
    maxx = g_004b5c70;
    {
        float py = dst->y;
        float px = dst->x;
        if (px < 0.0f) {
            cx = 1;
        } else if (px > (float)maxx) {
            cx = 2;
        } else {
            cx = 0;
        }
        if (py < 0.0f) {
            cy = 4;
        } else if (py > (float)maxy) {
            cy = 8;
        } else {
            cy = 0;
        }
        dst->flags = cy | cx;
    }

    h = (unsigned int)g_005d9410 ^ 0xa5a5a5a5u;
    g_005d9410++;
    return (Vert *)(h ^ 0xa5a5a5a5u);
}
