/*
 * probes/r_40cd60/cand.c -- 0x0040cd60 (380 B) reconstruction
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040cd60..0x0040cedc (GAME, TU 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Signature: __fastcall member (this in ecx, 2nd arg in edx) + 6 stack args
 *   (ret $0x18). Guarded by bit0 of this->f_248.
 * - Semantics: draws a right-aligned glyph cell. Variant A builds the cell from
 *   this->f_9c / this->f_a0, stamps its height (8 - this->f_2b6) and renders it via
 *   fn_424b60, then picks one of two column tables (g_00a37c78 / g_00a37c7a)
 *   depending on whether x is the last column (g_00a37c42 - 1). Variant B adds the
 *   mirror offset, draws via the current keyboard state (g_004b5c58) and finally
 *   renders the same cell.
 */

typedef struct Entity_40a340 {
    char pad0[0xa0];
    int f_a0;
    int pad1;
    int f_a8;
    char pad2[0x1e8 - 0xac];
    int f_1e8;
} Entity_40a340;

typedef struct Actor_40cd60 {
    char pad0[0x9c];
    int f_9c;
    int f_a0;
    char pad1[0x248 - 0xa4];
    unsigned char f_248;
    char pad2[0x254 - 0x249];
    int f_254;
    char pad3[0x2b6 - 0x258];
    unsigned short f_2b6;
} Actor_40cd60;

/* Projected glyph cell handed to the renderer. */
typedef struct GlyphCell {
    short x;
    short y;
    int index;
} GlyphCell;

extern short g_00a37c42;
extern short g_00a37c78;
extern short g_00a37c7a;
extern unsigned int *g_004b5c58;

extern int __fastcall fn_40a340(Entity_40a340 *self);
extern void __fastcall fn_40c460(int code, GlyphCell *out);
extern void __fastcall fn_424b60(GlyphCell *cell, int mode, int a, int b);
extern void __fastcall fn_42e7c0(int a, short b, int c, int d, int e);
extern int __stdcall fn_418d80(void);

/* Draw context handed over by value (24 B of stack). */
typedef struct MenuCtx {
    int x;
    int frame;
    int variant;
    int column;
    int mirror;
    int lock;
} MenuCtx;

void __fastcall t_40cd60(Actor_40cd60 *self, int enabled, MenuCtx ctx)
{
    GlyphCell cell;

    if (!(self->f_248 & 1))
        return;

    if (ctx.variant != 0) {
        if (ctx.column != 0)
            return;
        if (enabled == 0)
            return;

        if (fn_40a340((Entity_40a340 *)self) != 0)
            fn_40c460(self->f_9c, &cell);
        else
            fn_40c460(self->f_a0, &cell);

        cell.y = 8 - self->f_2b6;
        fn_424b60(&cell, 2, self->f_254, 0);

        if (ctx.x == g_00a37c42 - 1) {
            fn_42e7c0(g_00a37c78,
                      (short)(0x400 - (fn_418d80() & 0xff)),
                      ctx.frame, 2, 0);
        } else {
            fn_42e7c0(g_00a37c7a,
                      (short)(0x400 - (fn_418d80() & 0xff)),
                      ctx.frame, 2, 0);
        }
        return;
    }

    if (ctx.mirror != 0)
        ctx.x += 2;

    fn_42e7c0(ctx.x + 1,
              (short)(0x400 - (fn_418d80() & 0xff)),
              ctx.frame, 2, 0);

    if (!(*g_004b5c58 & 0x20))
        return;
    if (*g_004b5c58 & 0x100)
        return;
    if (ctx.lock != 0)
        return;

    if (fn_40a340((Entity_40a340 *)self) != 0)
        fn_40c460(self->f_9c, &cell);
    else
        fn_40c460(self->f_a0, &cell);

    cell.y = 8 - self->f_2b6;
    fn_424b60(&cell, 2, self->f_254, 0);
}
