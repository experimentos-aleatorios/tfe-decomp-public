/* PORT NOTES:
 * Target: PC.EXE VA 0x00426fc0 (708 B code / 720 B span, TU 13, GAME).
 * __fastcall (ecx = a, edx = b) plus four stack args (c, d, e, f), ret 0x10.
 *
 * Four 4-short vertex records exactly fill the 0x20-byte frame:
 *   t0/t2 = b-derived corners (y offset by -c / +d)
 *   t1/t3 = a-derived corners (y offset by -c / +d)
 * Two unrotated textured quads are submitted through fn_425880, then the yaw
 * angle from fn_41ae90 drives sin/cos (fn_40cff0 / fn_40d010) scaled by the two
 * radii e/f, the corners are rotated in the xz plane, and two rotated quads
 * are submitted.
 *
 * UV packing follows the verified sibling t_427840:
 *   ((unsigned short)g << 16) | low, (((unsigned int)g + 0xffff) << 16) | low.
 */
#include <windows.h>

extern unsigned short g_00a365de;
extern unsigned short g_00a3661e;
extern int g_00a2d814;
extern void __fastcall fn_425880(void *dst, void *src, void *a, void *b,
                                 int color, int p1, unsigned int p2,
                                 int p3, int p4, int tex);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern int __fastcall fn_41ae90(int dx, int dy);

void __fastcall t_426fc0(short *a, short *b, int c, int d, short e, short f)
{
    unsigned short t0[4];
    unsigned short t1[4];
    unsigned short t2[4];
    unsigned short t3[4];
    short az;
    int scale;
    int s0;
    int c0;
    int s1;
    int c1;

    t1[0] = a[0];
    t1[1] = (short)(a[1] - c);
    t1[2] = a[2];
    t0[0] = b[0];
    t0[1] = (short)(b[1] - c);
    t0[2] = b[2];
    t2[0] = b[0];
    t2[1] = (short)(b[1] + d);
    t2[2] = b[2];
    t3[0] = a[0];
    t3[1] = (short)(a[1] + d);
    t3[2] = a[2];

    fn_425880(t1, t0, a, b, 0x404040,
              (g_00a3661e << 16) | 0xe0c0,
              ((g_00a365de - 1) << 16) | 0x20e0df,
              0xfcc0, 0xfcdf, g_00a2d814);

    fn_425880(a, b, t3, t2, 0x404040,
              (g_00a3661e << 16) | 0xfcc0,
              ((g_00a365de - 1) << 16) | 0x20fcdf,
              0xe0c0, 0xe0df, g_00a2d814);

    {
        scale = (fn_41ae90((int)b[0] - (int)a[0], (int)a[2] - (int)b[2]) + 0x400) << 4;
        s0 = (int)fn_40cff0(scale) * e >> 14;
        c0 = (int)fn_40d010(scale) * e >> 14;
        s1 = (int)fn_40cff0(scale) * f >> 14;
        c1 = (int)fn_40d010(scale) * f >> 14;

        t1[1] = a[1];
        t0[1] = b[1];
        t2[1] = b[1];
        t3[1] = a[1];
        t1[0] = (short)(a[0] - c0);
        az = a[2];
        t1[2] = (short)(s0 + az);
        t0[0] = (short)(b[0] - c1);
        t0[2] = (short)(b[2] + s1);
        t2[0] = (short)(b[0] + c1);
        t2[2] = (short)(b[2] - s1);
        t3[0] = (short)(a[0] + c0);
        t3[2] = (short)(az - s0);
    }

    fn_425880(t1, t0, a, b, 0x404040,
              (g_00a3661e << 16) | 0xe0c0,
              ((g_00a365de - 1) << 16) | 0x20e0df,
              0xfcc0, 0xfcdf, g_00a2d814);

    fn_425880(a, b, t3, t2, 0x404040,
              (g_00a3661e << 16) | 0xfcc0,
              ((g_00a365de - 1) << 16) | 0x20fcdf,
              0xe0c0, 0xe0df, g_00a2d814);
}
