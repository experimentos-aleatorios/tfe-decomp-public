/*
 * src/g32/t_47a6d0.c -- Clean C reconstruction of PC.EXE 0x0047a6d0 (528 B span, TU 32)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047a6d0..0x0047a8e0 (TU 32, GAME), 520 B code / 528 B span,
 *   11 relocs; shares TU-32 .rdata constant 0x004aa5a0 (0.0f, 4 B) with t_479eb0.c.
 * - 2D viewport edge clipper with affine z/u/v interpolation: clips segment (from, to)
 *   against [0, width] x [0, height] (edge: 1=left, 2=right, 4=top, 8=bottom),
 *   interpolates out->z, out->u, out->v using t, and updates Cohen-Sutherland out->flags.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (528/528 B, differing=0, 11/11 relocs), 0 /W3 warnings,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct ClipVertex {
    float x;
    float y;
    float z;
    unsigned char reserved[0x0c];
    float u;
    float v;
    int flags;
} ClipVertex;

#define CLIP_MIN_X 0.0f
#define CLIP_MIN_Y 0.0f
#define CLIP_DELTA(a, b) ((a) - (b))

int __fastcall t_47a6d0(ClipVertex *out, ClipVertex *from, ClipVertex *to, int edge, int width, int height)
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
        out->y = tmp - (to->y - from->y) * t;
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

    {
        float dz = to->z - from->z;
        float bz = from->z;
        float bu;
        float bv;
        do {
            out->z = bz - dz * t;
        } while (0);
        bu = from->u;
        out->u = bu - CLIP_DELTA(to->u, from->u) * t;
        bv = from->v;
        out->v = bv - CLIP_DELTA(to->v, from->v) * t;
    }

    x = out->x;
    y = out->y;
    if (x < 0.0f) {
        flags = 1;
    } else if (x > (float)width) {
        flags = 2;
    } else {
        flags = 0;
    }
    if (y < 0.0f) {
        result = 4;
    } else if ((float)height < y) {
        result = 8;
    } else {
        result = 0;
    }
    out->flags = flags | result;
    return result;
}
