/* PORT NOTES (r_487020 / TU 85):
 * - Gouraud-shaded triangle rasterizer. Sorts the three 20-byte vertices by Y
 *   (descending) into max/mid/min, interpolates the long edge and the two short
 *   edges in 16.16 fixed point and emits one horizontal span per scanline via
 *   fn_486e30 (RGB555, mode 4) or fn_486f20 (RGB565).
 * - ctx: stride @0x00, base @0x0c, mode @0x2c. Vert = {int x, y; Color c}.
 * - Span keeps every 32-bit temporary in one frame slot (0x74 bytes total).
 */

typedef struct Color {
    int r, g, b;
} Color;

typedef struct Vert {
    int x, y;
    Color c;
} Vert;

typedef struct Tri {
    Vert v[3];
} Tri;

typedef struct Ctx {
    int stride;             /* 0x00 */
    int pad04[2];           /* 0x04 */
    unsigned short *base;   /* 0x0c */
    int pad10[7];           /* 0x10 */
    int mode;               /* 0x2c */
} Ctx;

typedef struct Span {
    int xmid, ymid;         /* 0x00 */
    unsigned short *row;    /* 0x08 */
    int xmin;               /* 0x0c */
    int sr, sg, sb;         /* 0x10 */
    int ymin, ymax, xmax;    /* 0x1c */
    int sdx, sdr, sdg, sdb;  /* 0x28 */
    int stride;             /* 0x38 */
    int ldx, ldr, ldg, ldb;  /* 0x3c */
    int dy;                 /* 0x4c */
    Color midc, minc, maxc;  /* 0x50 / 0x5c / 0x68 */
} Span;

extern void __fastcall fn_486e30(unsigned short *dst, unsigned int x1, unsigned int x2,
                                 int r1, int g1, int b1, int r2, int g2, int b2);
extern void __fastcall fn_486f20(unsigned short *dst, unsigned int x0, unsigned int x1,
                                 int c0r, int c0g, int c0b, int c1r, int c1g, int c1b);

void __cdecl t_487020(Ctx *ctx, Tri *t)
{
    Span s;
    int lx, lr, lg, lb;
    Vert *v0 = &t->v[0], *v1 = &t->v[1], *v2 = &t->v[2];

    s.stride = ctx->stride;

    if (v0->y > v1->y) {
        if (v0->y > v2->y) {
            s.ymax = v0->y; s.xmax = v0->x; s.maxc = v0->c;
            if (v2->y > v1->y) {
                s.ymid = v2->y; s.xmid = v2->x; s.midc = v2->c;
                s.ymin = v1->y; s.xmin = v1->x; s.minc = v1->c;
            } else {
                s.ymid = v1->y; s.xmid = v1->x; s.midc = v1->c;
                s.ymin = v2->y; s.xmin = v2->x; s.minc = v2->c;
            }
        } else {
            s.ymax = v2->y; s.xmax = v2->x; s.maxc = v2->c;
            s.ymid = v0->y; s.xmid = v0->x; s.midc = v0->c;
            s.ymin = v1->y; s.xmin = v1->x; s.minc = v1->c;
        }
    } else if (v1->y > v2->y) {
        s.ymax = v1->y; s.xmax = v1->x; s.maxc = v1->c;
        if (v2->y > v0->y) {
            s.ymid = v2->y; s.xmid = v2->x; s.midc = v2->c;
            s.ymin = v0->y; s.xmin = v0->x; s.minc = v0->c;
        } else {
            s.ymid = v0->y; s.xmid = v0->x; s.midc = v0->c;
            s.ymin = v2->y; s.xmin = v2->x; s.minc = v2->c;
        }
    } else {
        s.ymax = v2->y; s.xmax = v2->x; s.maxc = v2->c;
        s.ymid = v1->y; s.xmid = v1->x; s.midc = v1->c;
        s.ymin = v0->y; s.xmin = v0->x; s.minc = v0->c;
    }

    s.row = (unsigned short *)((char *)ctx->base + s.stride * s.ymin);

    if (s.ymax != s.ymin) {
        s.ldx = ((s.xmax - s.xmin) << 16) / (s.ymax - s.ymin);
        lx = (s.xmin << 16) + 0x8000;
        lr = s.minc.r << 16;
        lg = s.minc.g << 16;
        lb = s.minc.b << 16;
        s.ldr = ((s.minc.r - s.maxc.r) << 16) / (s.ymin - s.ymax);
        s.ldg = ((s.minc.g - s.maxc.g) << 16) / (s.ymin - s.ymax);
        s.ldb = ((s.minc.b - s.maxc.b) << 16) / (s.ymin - s.ymax);

        if (s.ymid != s.ymin) {
            s.dy = s.ymid - s.ymin;
            s.sdx = ((s.xmid - s.xmin) << 16) / s.dy;
            s.xmin = lx;
            s.sr = lr;
            s.sg = lg;
            s.sb = lb;
            s.sdr = ((s.minc.r - s.midc.r) << 16) / (s.ymin - s.ymid);
            s.sdg = ((s.minc.g - s.midc.g) << 16) / (s.ymin - s.ymid);
            s.sdb = ((s.minc.b - s.midc.b) << 16) / (s.ymin - s.ymid);
            if (s.ymin < s.ymid) {
                s.ymin = s.dy;
                do {
                    if (ctx->mode == 4)
                        fn_486e30(s.row, (lx >> 16) & 0xffff, (s.xmin >> 16) & 0xffff,
                                  lr, lg, lb, s.sr, s.sg, s.sb);
                    else
                        fn_486f20(s.row, (lx >> 16) & 0xffff, (s.xmin >> 16) & 0xffff,
                                  lr, lg, lb, s.sr, s.sg, s.sb);
                    lx += s.ldx;
                    s.xmin += s.sdx;
                    lr += s.ldr;
                    s.sr += s.sdr;
                    lg += s.ldg;
                    s.sg += s.sdg;
                    lb += s.ldb;
                    s.sb += s.sdb;
                    s.row = (unsigned short *)((char *)s.row + s.stride);
                } while (--s.ymin);
            }
        }

        if (s.ymax != s.ymid) {
            s.dy = s.ymax - s.ymid;
            s.sdx = ((s.xmax - s.xmid) << 16) / s.dy;
            s.xmin = (s.xmid << 16) + 0x8000;
            s.sr = s.midc.r << 16;
            s.sg = s.midc.g << 16;
            s.sb = s.midc.b << 16;
            s.sdr = ((s.midc.r - s.maxc.r) << 16) / (s.ymid - s.ymax);
            s.sdg = ((s.midc.g - s.maxc.g) << 16) / (s.ymid - s.ymax);
            s.sdb = ((s.midc.b - s.maxc.b) << 16) / (s.ymid - s.ymax);
            if (s.ymid <= s.ymax) {
                s.xmax = s.dy + 1;
                do {
                    if (ctx->mode == 4)
                        fn_486e30(s.row, (unsigned short)(lx >> 16), (unsigned short)(s.xmin >> 16),
                                  lr, lg, lb, s.sr, s.sg, s.sb);
                    else
                        fn_486f20(s.row, (lx >> 16) & 0xffff, (s.xmin >> 16) & 0xffff,
                                  lr, lg, lb, s.sr, s.sg, s.sb);
                    lx += s.ldx;
                    s.xmin += s.sdx;
                    lr += s.ldr;
                    s.sr += s.sdr;
                    lg += s.ldg;
                    s.sg += s.sdg;
                    lb += s.ldb;
                    s.sb += s.sdb;
                    s.row = (unsigned short *)((char *)s.row + s.stride);
                } while (--s.xmax);
            }
        } else {
            if (ctx->mode == 4)
                fn_486e30(s.row, (lx >> 16) & 0xffff, s.xmid,
                          lr, lg, lb, s.midc.r, s.midc.g, s.midc.b);
            else
                fn_486f20(s.row, (lx >> 16) & 0xffff, s.xmid,
                          lr, lg, lb, s.midc.r, s.midc.g, s.midc.b);
        }
    } else {
        if (ctx->mode == 4)
            fn_486e30(s.row, s.xmax, s.xmid,
                      s.maxc.r << 16, s.maxc.g << 16, s.maxc.b << 16,
                      s.maxc.r << 16, s.maxc.g << 16, s.maxc.b << 16);
        else
            fn_486f20(s.row, s.xmax, s.xmid,
                      s.maxc.r << 16, s.maxc.g << 16, s.maxc.b << 16,
                      s.maxc.r << 16, s.maxc.g << 16, s.maxc.b << 16);
        if (ctx->mode == 4)
            fn_486e30(s.row, s.xmid, s.xmin,
                      s.midc.r << 16, s.midc.g << 16, s.midc.b << 16,
                      s.minc.r << 16, s.minc.g << 16, s.minc.b << 16);
        else
            fn_486f20(s.row, s.xmid, s.xmin,
                      s.midc.r << 16, s.midc.g << 16, s.midc.b << 16,
                      s.minc.r << 16, s.minc.g << 16, s.minc.b << 16);
    }
}
