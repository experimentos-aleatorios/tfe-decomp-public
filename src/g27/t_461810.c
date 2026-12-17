/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00461810..0x00461875 (TU 27).
 * - __fastcall(ecx=x0, edx=y0), 4 stack args, ret 0x10.
 * - Marks 32x32 tile grid region: grid[0x8010 + tx*8 + ty] |= flag.
 */
typedef unsigned char u8;

void __fastcall t_461810(int x0, int y0, int x1, int y1, u8 *grid, u8 flag)
{
    int tx1;
    int ty1;
    int ty0;

    if (grid == 0)
        return;

    tx1 = x1;
    ty1 = y1;
    x0 &= 0xFF;
    y0 &= 0xFF;
    ty0 = y0;
    tx1 = tx1 + x0 - 1;
    ty1 = ty1 + y0 - 1;
    x0 >>= 5;
    tx1 >>= 5;
    y0 = x0;
    ty0 >>= 5;
    ty1 >>= 5;

    if (y0 <= tx1) {
        int cols;
        u8 *col;

        cols = tx1 - y0;
        col = grid + y0 * 8 + 0x8010;
        cols++;
        do {
            int row;

            row = ty0;
            if (row <= ty1) {
                do {
                    col[row] |= flag;
                    row++;
                } while (row <= ty1);
            }
            col += 8;
            cols--;
        } while (cols != 0);
    }
}
