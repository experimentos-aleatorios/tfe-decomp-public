/*
 * probes/r_49a980/READABLE.c -- Clean C reconstruction of 0x0049a980 (433 B + 15 B align = 448 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049a980..0x0049ab31 (TU 101 / GAME), fastcall member routine.
 * - Semantics: sanity/limit validation of a grid descriptor object, then it computes the
 *   texel/UV scaling factors for every grid cell and stores the maximum extents.
 *     1) If width/height (0x18/0x1c), cell count (0x34) or page count (0x20) are
 *        non-positive, raise diagnostic 0x1f through the object's term* error channel.
 *     2) Clamp: width/height above 0xffdc (65500) raise diagnostic 0x28 and set the
 *        reported limit to 0xffdc.
 *     3) Require format (0x30) == 8, else raise 0x0d reporting the actual format.
 *     4) Require cell count <= 10, else raise 0x18 reporting count/limit.
 *     5) Pass 1: for each of the f34 cells validate the 1..4 tile size (w=+0x08, h=+0x0c),
 *        raising 0x10 on violation, and track the maxima in fe0/fe4 (start at 1).
 *     6) Pass 2: per cell store its index and the derived values
 *        f24 = 8, f1c/f20 = scaled size (x8), f28/f2c = unscaled size, f30 = 1.
 *     7) fe8 = height / (fe4 * 8).
 * - Helper: fn_4969b0() is a signed divide; the shift of fe0/fe4 by 3 gives the *8 divisor.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Idiom used: walking the cell array with a self-incrementing pointer + index (`c++`)
 *   instead of `&cells[i]` makes MSVC hoist the running pointer into a register and index
 *   off it with negative-relative displacements, matching the target exactly.
 * - Verification: 448/448 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj Obj;

/* Error/termination channel at obj->term (+0x00). */
typedef struct Term {
    void (__fastcall *raise)(Obj *self); /* +0x00 */
    unsigned char pad04[0x10];
    int code;                            /* +0x14 : diagnostic id */
    int a;                               /* +0x18 : reported value / limit */
    int b;                               /* +0x1c : reported secondary limit */
} Term;

/* One grid cell, stride 0x54. */
typedef struct Cell {
    int f00;                     /* +0x00 */
    int index;                   /* +0x04 */
    int w;                       /* +0x08 : tile width  (1..4) */
    int h;                       /* +0x0c : tile height (1..4) */
    unsigned char pad10[0x0c];   /* +0x10 */
    int f1c;                     /* +0x1c */
    int f20;                     /* +0x20 */
    int f24;                     /* +0x24 */
    int f28;                     /* +0x28 */
    int f2c;                     /* +0x2c */
    int f30;                     /* +0x30 */
    unsigned char pad34[0x20];   /* +0x34 */
} Cell;                          /* sizeof == 0x54 */

/* The grid/page descriptor operated on. */
struct Obj {
    Term *term;                  /* +0x00 */
    unsigned char pad04[0x14];
    int f18;                     /* +0x18 : width  (pixels) */
    int f1c;                     /* +0x1c : height (pixels) */
    int f20;                     /* +0x20 : page count */
    unsigned char pad24[0x0c];
    int f30;                     /* +0x30 : pixel format (must be 8) */
    int f34;                     /* +0x34 : cell count (<= 10) */
    unsigned char pad38[4];
    Cell *cells;                 /* +0x3c : cell array base */
    unsigned char pad40[0xa0];
    int fe0;                     /* +0xe0 : max tile width found  */
    int fe4;                     /* +0xe4 : max tile height found */
    int fe8;                     /* +0xe8 : uv scale denominator  */
};

extern int __fastcall fn_4969b0(int value, int divisor);

void __fastcall t_49a980(Obj *self)
{
    int i;
    Cell *c;

    if ((unsigned int)self->f1c <= 0 || (unsigned int)self->f18 <= 0 ||
        self->f34 <= 0 || self->f20 <= 0) {
        self->term->code = 0x1f;
        self->term->raise(self);
    }

    if (self->f1c > 0xffdc || self->f18 > 0xffdc) {
        self->term->code = 0x28;
        self->term->a = 0xffdc;
        self->term->raise(self);
    }

    if (self->f30 != 8) {
        self->term->code = 0x0d;
        self->term->a = self->f30;
        self->term->raise(self);
    }

    if (self->f34 > 10) {
        self->term->code = 0x18;
        self->term->a = self->f34;
        self->term->b = 10;
        self->term->raise(self);
    }

    self->fe0 = 1;
    self->fe4 = 1;

    /* Pass 1: validate tile sizes and collect the maxima. */
    for (c = self->cells, i = 0; i < self->f34; i++, c++) {
        if (c->w <= 0 || c->w > 4 || c->h <= 0 || c->h > 4) {
            self->term->code = 0x10;
            self->term->raise(self);
        }
        self->fe0 = self->fe0 > c->w ? self->fe0 : c->w;
        self->fe4 = self->fe4 > c->h ? self->fe4 : c->h;
    }

    /* Pass 2: derive per-cell scale factors. */
    for (c = self->cells, i = 0; i < self->f34; i++, c++) {
        c->index = i;
        c->f24 = 8;
        c->f1c = fn_4969b0(c->w * self->f18, self->fe0 << 3);
        c->f20 = fn_4969b0(c->h * self->f1c, self->fe4 << 3);
        c->f28 = fn_4969b0(c->w * self->f18, self->fe0);
        c->f2c = fn_4969b0(c->h * self->f1c, self->fe4);
        c->f30 = 1;
    }

    self->fe8 = fn_4969b0(self->f1c, self->fe4 << 3);
}
