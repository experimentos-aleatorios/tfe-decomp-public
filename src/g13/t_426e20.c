/* PORT NOTES:
 * probes/r_426e20/cand.c -- Clean C reconstruction of 0x00426e20
 * Target: PC.EXE VA 0x00426e20..0x00426fb2 (403 B code / 416 B span), GAME TU 13.
 * __fastcall: ecx=self, edx=arg (3 shorts: x,y,z).
 */
#include <stddef.h>

typedef struct Arg { short x; short y; short z; } Arg;
typedef struct Self { char pad[0x20]; short f20; } Self;
typedef struct Transform {
    char pad0[0x04];
    short f04;          /* 0x04 */
    char pad06[0x06];
    short f0c;          /* 0x0c */
    char pad0e[0x06];
    short x;            /* 0x14 */
    short y;            /* 0x16 */
    short z;            /* 0x18 */
    short f1a;          /* 0x1a */
    short f1c;          /* 0x1c */
    short f1e;          /* 0x1e */
    short f20;          /* 0x20 */
    char pad22[0x26];
} Transform;

extern void __fastcall fn_422d50(Transform *self);
extern void __fastcall fn_425880(void *r12, void *r8, void *r4, void *r0,
                                 int a5, int a6, unsigned int a7, int a8,
                                 int a9, int a10);
extern short g_00a5c66a;
extern unsigned short g_00a365e2;
extern unsigned int g_00a3661c;
extern int g_00a2d814;

void __fastcall t_426e20(Self *self, Arg *arg)
{
    Transform xf;
    short arr[16];
    short v;
    int colorA;
    int colorB;

    xf.x = arg->x;
    xf.y = arg->y;
    xf.z = arg->z;
    xf.f1c = 0;
    xf.f1e = (short)-g_00a5c66a;
    xf.f20 = self->f20;

    fn_422d50(&xf);

    self->f20 = (short)(self->f20 + 0x84);

    arr[9]  = (short)0xffc0;
    arr[13] = (short)0xffc0;
    arr[4]  = (short)0xffc0;
    arr[12] = (short)0xffc0;
    arr[1]  = 0x40;
    arr[5]  = 0x40;
    arr[0]  = 0x40;
    arr[8]  = 0x40;

    colorB = (unsigned short)g_00a3661c;
    colorA = (unsigned int)g_00a365e2 + 0xffffu;

    arr[2]  = 0;
    arr[6]  = 0;
    arr[10] = 0;
    arr[14] = 0;

    fn_425880(&arr[12], &arr[8], &arr[4], &arr[0],
              0x464646, (colorB << 16) | 0x40c0, (colorA << 16) | 0x2040ff, 0x7fc0, 0x7fff, g_00a2d814);

    xf.f20 = (short)-self->f20;
    fn_422d50(&xf);

    v = (short)0xffe0;
    arr[9]  = v;
    arr[13] = v;
    arr[4]  = v;
    arr[12] = v;
    v = 0x20;
    arr[1]  = v;
    arr[5]  = v;
    arr[0]  = v;
    arr[8]  = v;

    colorA = (unsigned short)g_00a365e2 - 1;
    colorA = colorA + 0x10000;
    colorB = (unsigned short)g_00a3661c;

    fn_425880(&arr[12], &arr[8], &arr[4], &arr[0],
              0x464646, (colorB << 16) | 0x40c0, (colorA << 16) | 0x2040ff, 0x7fc0, 0x7fff, g_00a2d814);
}
