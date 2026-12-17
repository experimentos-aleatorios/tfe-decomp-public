/*
 * probes/r_468d10/cand.c -- Candidate for 0x00468d10
 * PORT NOTES:
 * - __fastcall: context in ecx, unused register arg; six float args on stack.
 * - Appends a 0x28-byte point after a capacity check; scale 0 maps to 1.0f.
 */
extern int __cdecl fn_45b2b0(int, const char *);
extern const char g_004b5cf8[];
extern const float g_004aa3c8;
extern const float g_004aa3e4;
extern int g_004b5c70;
extern int g_004b5c74;

typedef struct Pt28 {
    float x;
    float y;
    float scale;
    float a;
    float b;
    float c;
    unsigned char pad_18[8];
    unsigned int flags;
    unsigned char pad_24[4];
} Pt28;

typedef struct Ctx {
    unsigned char pad[0x927c0];
    Pt28 *cur;
} Ctx;

unsigned int __fastcall t_468d10(Ctx *ctx, int unused,
                                float f1, float f2, float f3,
                                float f4, float f5, float f6)
{
    Pt28 **slot;
    Pt28 *p;
    int maxx, maxy;
    unsigned int xflags, yflags;
    float px, py;

    (void)unused;
    slot = &ctx->cur;
    if (*slot >= (Pt28 *)slot)
        fn_45b2b0(0, g_004b5cf8);

    (*slot)->x = f1;
    (*slot)->y = f2;
    (*slot)->a = f4;
    (*slot)->b = f5;
    (*slot)->c = f6;
    if (!f3)
        f3 = g_004aa3e4;
    (*slot)->scale = f3;

    p = *slot;
    maxy = g_004b5c74;
    maxx = g_004b5c70;
    px = p->x;
    py = p->y;
    if (px < g_004aa3c8)
        xflags = 1u;
    else if (px > (float)maxx)
        xflags = 2u;
    else
        xflags = 0u;
    if (py < g_004aa3c8)
        yflags = 4u;
    else if (py > (float)maxy)
        yflags = 8u;
    else
        yflags = 0u;
    p->flags = xflags | yflags;

    return (unsigned int)(*slot)++ ^ 0xa5a5a5a5u;
}
