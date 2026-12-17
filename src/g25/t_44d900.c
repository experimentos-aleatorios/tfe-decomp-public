/*
 * probes/r_44d900/READABLE.c -- Clean C reconstruction of 0x0044d900 (148 B code / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d900..0x0044d9a0 (TU 25, GAME).
 * - Semantics: Advances animation frame counter g_00a2d4a5 (range 0x00-0x5F).
 *   On odd frames, increments and wraps to 0 at 0x60. On even frames, computes
 *   a 40x40 sprite rect from frame index (frame>>1): col = index&7, row = index>>3,
 *   rect.x = (col+8)*40, rect.y = row*40+256, rect.w=h=40, then calls
 *   fn_458330(&rect, 0xF3, 0x1AD) and increments/wraps the counter.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 160/160 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Rect16 {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} Rect16;

extern unsigned char g_00a2d4a5;
extern void __fastcall fn_458330(Rect16 *rect, int a2, int a3);

void __fastcall t_44d900(void)
{
    unsigned char c;
    unsigned char al;
    Rect16 rect;

    c = g_00a2d4a5;
    al = (unsigned char)(c >> 1);
    if (c & 1) {
        c++;
        g_00a2d4a5 = c;
        if (c == 0x60) {
            g_00a2d4a5 = 0;
            return;
        }
        return;
    }

    {
        unsigned short col;
        unsigned short row;

        col = (unsigned short)(al & 7);
        row = (unsigned short)(al >> 3);
        rect.x = (unsigned short)((col + 8) * 40);
        rect.y = (unsigned short)(row * 40 + 256);
        rect.w = 40;
        rect.h = 40;
        fn_458330(&rect, 0xF3, 0x1AD);
    }

    al = g_00a2d4a5;
    al++;
    g_00a2d4a5 = al;
    if (al != 0x60) {
        return;
    }
    g_00a2d4a5 = 0;
}
