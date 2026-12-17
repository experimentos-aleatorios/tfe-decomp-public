/* PORT NOTES (draft) */

typedef struct ClipBox {
    int reserved;
    int width;
    int height;
} ClipBox;

int __fastcall t_45d8c0(ClipBox *box, int *px0, int *py0, int *px1, int *py1)
{
    int w;
    int h;
    int x0;
    int x1;
    int y0;
    int y1;
    int dx;
    int dy;

    x0 = *px0;
    x1 = *px1;
    y0 = *py0;
    y1 = *py1;

    if (x0 < 0 && x1 < 0)
        return 0;

    w = box->width;
    if (x0 >= w && x1 >= w)
        return 0;

    if (y0 < 0 && y1 < 0)
        return 0;

    h = box->height;
    if (y0 >= h && y1 >= h)
        return 0;

    dx = x1 - x0;
    if (dx == 0)
        return 1;

    dy = y1 - y0;
    if (dy == 0)
        return 1;

    if (x0 < 0) {
        y0 -= dy * x0 / dx;
        x0 = 0;
    } else if (x0 >= w) {
        y0 -= (x0 - w + 1) * dy / dx;
        x0 = w - 1;
    }

    if (x1 < 0) {
        y1 = y0 - dy * x0 / dx;
        x1 = 0;
    } else if (x1 >= w) {
        y1 = y0 + (w - x0 - 1) * dy / dx;
        x1 = w - 1;
    }

    if (y0 < 0) {
        x0 -= dx * y0 / dy;
        y0 = 0;
    } else if (y0 >= h) {
        x0 -= (y0 - h + 1) * dx / dy;
        y0 = h - 1;
    }

    if (y1 < 0) {
        x1 = x0 - dx * y0 / dy;
        y1 = 0;
    } else if (y1 >= h) {
        x1 = x0 + (h - y0 - 1) * dx / dy;
        y1 = h - 1;
    }

    *px0 = x0;
    *px1 = x1;
    *py0 = y0;
    *py1 = y1;
    return 1;
}
