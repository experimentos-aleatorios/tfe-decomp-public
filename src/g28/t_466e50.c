/*
 * probes/r_466e50/READABLE.c -- Clean C reconstruction of 0x00466e50.
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466e50..0x00466fbf (TU 28, 358 B code + align padding).
 * - Semantics: emit edge vertices for each point pair, then close the polygon.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: spelling the closing index as `npoints - 1` makes the tail
 *   recompute the pointer delta from the spilled count, as in the target.
 */

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct PolyVertex {
    float x;
    float y;
    int z;
    float w;
    unsigned char b;
    unsigned char g;
    unsigned char r;
    unsigned char a;
    unsigned char pad[3];
    unsigned char code;
    int sx;
    int sy;
} PolyVertex;

extern PolyVertex g_005f1618[];
extern int g_00694618[];
extern int g_0069e258;
extern int g_0069e264;

int __fastcall t_466e50(Vec2 **pts, int npoints)
{
    int i, j;

    for (i = 0; i < npoints - 1; i++) {
        g_00694618[g_0069e264++] = g_0069e258;
        for (j = 0; j < 2; j++) {
            float t;
            t = pts[i + j]->x;
            g_005f1618[g_0069e258].x = t;
            t = pts[i + j]->y;
            g_005f1618[g_0069e258].y = t;
            g_005f1618[g_0069e258].w = 1.0f;
            g_005f1618[g_0069e258].z = 0;
            g_005f1618[g_0069e258].sx = 0;
            g_005f1618[g_0069e258].sy = 0;
            g_005f1618[g_0069e258].r = 0xff;
            g_005f1618[g_0069e258].g = 0xff;
            g_005f1618[g_0069e258].b = 0xff;
            g_005f1618[g_0069e258].a = 0xff;
            g_005f1618[g_0069e258].code = 0xff;
            g_0069e258++;
        }
    }

    g_00694618[g_0069e264++] = g_0069e258;
    for (j = 0; j < 2; j++) {
        float t;
        t = pts[j * (npoints - 1)]->x;
        g_005f1618[g_0069e258].x = t;
        t = pts[j * (npoints - 1)]->y;
        g_005f1618[g_0069e258].y = t;
        g_005f1618[g_0069e258].w = 1.0f;
        g_005f1618[g_0069e258].z = 0;
        g_005f1618[g_0069e258].sx = 0;
        g_005f1618[g_0069e258].sy = 0;
        g_005f1618[g_0069e258].r = 0xff;
        g_005f1618[g_0069e258].g = 0xff;
        g_005f1618[g_0069e258].b = 0xff;
        g_005f1618[g_0069e258].a = 0xff;
        g_005f1618[g_0069e258].code = 0xff;
        g_0069e258++;
    }

    return 1;
}
