/*
 * probes/r_42e660/READABLE.c -- Clean C reconstruction of 0x0042e660 (t_42e660)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e660..0x0042e730 (TU 14, GAME, 210 B code / 224 B span).
 * - __fastcall: (ecx=int idx, edx=short flag, stack=void *obj)
 * - Looks up a flags word in g_00a3777c (stride 12 bytes per idx*3).
 * - Bit 1 clear -> return 0. obj==NULL -> return 1.
 * - Bit 2 clear: squared 2D distance from camera (g_00a5c660/g_00a5c664)
 *   to obj; flag==0 uses obj+0x200/+0x208 (s16.8 >>8), else obj+0x0C/+0x10
 *   (shorts). If dist2 > 0x57E400 return 1.
 * - Scans 24 slots at g_00a37260 (stride 0x14): active (w0C!=0), f0!=NULL,
 *   f0->flags8 bit1 set, obj == f4 -> return 1. Else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ObjPos {
    char pad0[0x0C];
    short x0C;
    char pad0E[2];
    short y10;
    char pad12[0x200 - 0x12];
    int x200;
    int pad204;
    int y208;
} ObjPos;

typedef struct ObjFlags {
    char pad0[8];
    u8 flags8;
} ObjFlags;

typedef struct Slot {
    ObjFlags *f0;   /* +0x00 */
    void     *f4;   /* +0x04 */
    int       pad08;
    short     w0C;  /* +0x0C */
    short     pad0E;
    int       pad10;
} Slot; /* 0x14 */

extern u16   g_00a3777c[];
extern short g_00a5c660;
extern short g_00a5c664;
extern Slot  g_00a37260[24];

int __fastcall t_42e660(int idx, short flag, void *obj)
{
    u16 v;
    short i;
    int dy;
    int dx;

    v = *(u16 *)((char *)g_00a3777c + idx * 12);

    if ((v & 2) == 0) {
        return 0;
    }

    if (obj == 0) {
        return 1;
    }

    if ((v & 4) == 0) {
        if (flag == 0) {
            dx = (((ObjPos *)obj)->x200 >> 8) - g_00a5c660;
            dy = (((ObjPos *)obj)->y208 >> 8) + g_00a5c664;
        } else {
            dx = ((ObjPos *)obj)->x0C - g_00a5c660;
            dy = ((ObjPos *)obj)->y10 + g_00a5c664;
        }
        if (dx * dx + dy * dy > 0x57E400) {
            return 1;
        }
    }

    for (i = 0; i < 24; i++) {
        if (g_00a37260[i].w0C != 0 &&
            g_00a37260[i].f0 != 0 &&
            (g_00a37260[i].f0->flags8 & 2) != 0 &&
            obj == g_00a37260[i].f4) {
            return 1;
        }
    }

    return 0;
}
