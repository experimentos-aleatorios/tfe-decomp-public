/*
 * src/g32/t_47b010.c -- Clean C reconstruction of PC.EXE 0x0047b010 (448 B span, TU 32)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047b010..0x0047b1d0 (TU 32, GAME), 448 B span, 11 relocs.
 * - 2D viewport edge clipper (callback assigned to g_007bce50): intersects segment
 *   (from, to) with one edge of [0, width] x [0, height] (1=left x=0, 2=right x=width,
 *   4=top y=0, 8=bottom y=height), writes clipped (out->x, out->y), and stores the
 *   updated Cohen-Sutherland outcode in out->flags.
 * - Callers (t_47b1d0 / t_47b3b0) may pass out == from or out == to, so endpoint
 *   coordinates are read into locals before storing the clipped edge coordinate.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (448/448 B, differing=0, 11/11 relocs), 0 /W3 warnings,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct ClipVertex {
    float x;
    float y;
    unsigned char reserved[0x18];
    int flags;
} ClipVertex;

#define CLIP_MIN_X 0.0f
#define CLIP_MIN_Y 0.0f
#define CLIP_DELTA(a, b) ((a) - (b))

extern const float g_004aa5a0;

int __fastcall t_47b010(ClipVertex *out, ClipVertex *from, ClipVertex *to, int edge, int width, int height)
{
    int result;
    int flags;
    float x;
    float y;
    float t;

    switch (edge) {
    case 1: {
        float tmp;
        tmp = to->x;
        do {
            t = (from->x - CLIP_MIN_X) / (tmp - from->x);
        } while (0);
        tmp = from->y;
        out->y = tmp - CLIP_DELTA(to->y, from->y) * t;
        out->x = CLIP_MIN_X;
        break;
    }
    case 2: {
        float edge_x = (float)width;
        float tmp;
        float to_x;
        tmp = from->x;
        do {
            to_x = to->x;
            t = (tmp - edge_x) / (to_x - from->x);
        } while (0);
        tmp = from->y;
        out->y = tmp - CLIP_DELTA(to->y, from->y) * t;
        out->x = edge_x;
        break;
    }
    case 4: {
        float fy;
        float fy0;
        float base_x;
        float tx;
        float fx;
        fy = from->y;
        fy0 = from->y;
        t = (fy - CLIP_MIN_Y) / CLIP_DELTA(to->y, fy0);
        base_x = from->x;
        tx = to->x;
        fx = from->x;
        out->x = base_x - (tx - fx) * t;
        out->y = CLIP_MIN_Y;
        break;
    }
    case 8: {
        float edge_y = (float)height;
        float tmp;
        float to_y;
        float tx;
        float fx;
        tmp = from->y;
        do {
            to_y = to->y;
            t = (tmp - edge_y) / (to_y - from->y);
        } while (0);
        tmp = from->x;
        tx = to->x;
        fx = from->x;
        out->x = tmp - (tx - fx) * t;
        out->y = edge_y;
        break;
    }
    }

    x = out->x;
    y = out->y;
    if (x < g_004aa5a0) {
        flags = 1;
    } else if (x > (float)width) {
        flags = 2;
    } else {
        flags = 0;
    }
    if (y < g_004aa5a0) {
        result = 4;
    } else if ((float)height < y) {
        result = 8;
    } else {
        result = 0;
    }
    out->flags = flags | result;
    return result;
}
