#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>
/* PORT NOTES:
 * Target: PC.EXE @ 0x0046af70 (250 B code / 256 B span)
 * __fastcall(ecx=src, edx=dst, stack: dstRect, srcRect, y)
 * Stretches a src rectangle to a dst rectangle with point sampling.
 */
typedef struct Surface {
    int stride;
    int pad1;
    int pad2;
    unsigned char *pixels;
} Surface;

typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

void __fastcall t_46af70(Surface *src, Surface *dst, Rect *srcRect, Rect *dstRect, int unused)
{
    int y;
    int xStep;
    int yStep;
    int srcY;
    unsigned char *srcRow;
    int x;
    unsigned char *dstRow;
    int srcX;

    xStep = ((srcRect->right - srcRect->left + 1) << 16) / (dstRect->right - dstRect->left + 1);
    yStep = ((srcRect->bottom - srcRect->top + 1) << 16) / (dstRect->bottom - dstRect->top + 1);
    srcX = srcRect->left << 16;
    srcY = srcRect->top << 16;
    srcRow = src->pixels + src->stride * srcRect->top + srcRect->left;
    dstRow = dst->pixels + dst->stride * dstRect->top + dstRect->left;

    y = dstRect->top;
    if (y < dstRect->bottom)
    {
        do
        {
            x = dstRect->left;
            if (x < dstRect->right)
            {
                do
                {
                    dstRow[x] = srcRow[srcX >> 16];
                    srcX += xStep;
                    x++;
                }
                while (x < dstRect->right);
            }
            srcX = srcRect->left << 16;
            srcY += yStep;
            dstRow = dst->pixels + y * dst->stride;
            srcRow = src->pixels + src->stride * (srcY >> 16);
            y++;
        }
        while (y < dstRect->bottom);
    }
}
