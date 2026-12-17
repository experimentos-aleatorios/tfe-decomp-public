/*
 * probes/r_45c600/READABLE.c -- Clean C reconstruction of 0x0045c600 (104 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c600..0x0045c670 (TU 27, GAME).
 * - Semantics: Given an index into a grid/tile object, checks whether `idx`
 *   falls within `[start, start + count)`. If so, computes the cell row/col
 *   from `rel = idx - start`, derives a pixel rectangle
 *   `(left=col*w, top=row*h, right=left+w-1, bottom=top+h-1)`, and forwards
 *   it to fn_45e1f0 (0x0045e1f0) with the object's image/context pointer,
 *   param2, the rectangle, and three trailing arguments.
 * - Layout (partial): +0x00 image/context ptr, +0x08 cellW, +0x0C cellH,
 *   +0x10 cols, +0x18 start, +0x1C count. +0x04/+0x14 unused here.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct TileGrid {
    void *image;
    int reserved_04;
    int cell_w;
    int cell_h;
    int cols;
    int reserved_14;
    int start;
    int count;
} TileGrid;

extern void __fastcall fn_45e1f0(void *image, int param2, int left, int top,
                                 int right, int bottom, int a3, int a4, int a5);

void __fastcall t_45c600(TileGrid *grid, int param2, int idx, int a3, int a4, int a5)
{
    int rel;
    int cols;
    int row;
    int col;
    int h;
    int w;
    int top;
    int left;

    if (idx < grid->start)
        return;
    if (idx >= grid->start + grid->count)
        return;

    rel = idx - grid->start;
    cols = grid->cols;
    row = rel / cols;
    h = grid->cell_h;
    col = rel % cols;
    w = grid->cell_w;
    top = row * h;
    left = col * w;
    fn_45e1f0(grid->image, param2, left, top,
              left + w - 1, top + h - 1,
              a3, a4, a5);
}
