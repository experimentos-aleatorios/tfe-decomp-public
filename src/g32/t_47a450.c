/*
 * src/g32/t_47a450.c -- Clean C reconstruction of PC.EXE 0x0047a450 (640 B span, TU 32)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047a450..0x0047a6d0 (TU 32, GAME), 628 B code / 640 B span,
 *   11 relocs; shares TU-32 .rdata constant 0x004aa5a0 (0.0f, 4 B) with t_479eb0.c.
 * - 2D viewport edge clipper with perspective-correct z/u/v interpolation: clips segment
 *   (from, to) against [0, width] x [0, height] (edge: 1=left, 2=right, 4=top, 8=bottom),
 *   interpolates out->z linearly and out->u/out->v via (u*z, v*z) divided by out->z,
 *   and updates Cohen-Sutherland out->flags.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (640/640 B, differing=0, 11/11 relocs), 0 /W3 warnings,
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

int __fastcall t_47a450(ClipVertex *out, ClipVertex *from, ClipVertex *to, int edge, int width, int height)
{
    int result;
    int flags;
    float x;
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
        float bz = from->z;
        float fu;
        float fv;
        float oz;
        oz = bz - CLIP_DELTA(to->z, from->z) * t;
        out->z = oz;
        fu = from->u;
        {
            float out_z = oz;
            oz = from->z;
            do {
                out->u = (fu * oz - ((to->u) * (to->z) - (from->u) * (from->z)) * t) / out_z;
            } while (0);
        }
        fu = out->z;
        fv = from->v;
        oz = from->z;
        do {
            out->v = (fv * oz - (((to->v) * (to->z)) - (from->v) * from->z) * t) / fu;
        } while (0);
    }

    x = out->x;
    t = out->y;
    if (x < 0.0f) {
        flags = 1;
    } else if (x > (float)width) {
        flags = 2;
    } else {
        flags = 0;
    }
    if (t < 0.0f) {
        result = 4;
    } else if ((float)height < t) {
        result = 8;
    } else {
        result = 0;
    }
    out->flags = flags | result;
    return result;
}
