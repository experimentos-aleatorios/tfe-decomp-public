/*
 * probes/r_4385a0/cand.c -- Clean C reconstruction of 0x004385a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004385a0..0x00438664 (196 B code / 208 B span)
 * - Semantics: Scans a 432-entry object pointer table at 0x00a312e4. For each
 *   active object with flag 0x8000 in +0x24 and flag bit0 in +0x2c, checks if
 *   abs(obj->b2e - param2) <= 5 and abs(obj->b2f - param3) <= 5. Computes
 *   squared distance between (a1->w14 + obj->w0c, obj->w10 - a1->w18) and
 *   compares against a threshold derived from a1->w0 (0x4000 if type==7,
 *   ((a1->w2e*64)>>8)^2 if type==3, else 0). If within threshold, calls
 *   fn_418ae0(obj, 0x25, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
  * EXTRA_FLAGS: /nologo /Gr /O2 /Op /c
 */

#include <stdlib.h>

typedef struct Obj4385 {
    int f00;
    char pad04[8];
    short w0c;
    char pad0e[2];
    short w10;
    char pad12[18];
    unsigned int f24;
    char pad28[4];
    unsigned char f2c;
    char pad2d[1];
    unsigned char b2e;
    unsigned char b2f;
} Obj4385;

typedef struct Src4385 {
    short w00;
    char pad02[18];
    short w14;
    char pad16[2];
    short w18;
    char pad1a[20];
    short w2e;
} Src4385;

extern Obj4385 *g_00a312e4[432];
extern void __fastcall fn_418ae0(Obj4385 *obj, int cmd, int arg);

void __fastcall t_4385a0(Src4385 *a1, int param2, int param3)
{
    int i;
    Obj4385 *obj;
    int dx;
    int dy;
    int dist;
    int thresh;
    short type;

    for (i = 0; i < 432; i++) {
        obj = g_00a312e4[i];
        if (obj == 0)
            continue;
        if (obj->f00 == 0)
            continue;
        if (!(obj->f2c & 1))
            continue;
        if (!(obj->f24 & 0x8000))
            continue;
        dx = abs((int)obj->b2e - param2);
        if (dx > 5)
            continue;
        dy = abs((int)obj->b2f - param3);
        if (dy > 5)
            continue;

        dx = (int)a1->w14 + (int)obj->w0c;
        dx = dx * 1;
        dy = (int)obj->w10 - (int)a1->w18;
        dist = dx * dx + dy * dy;

        type = a1->w00;
        thresh = 0;
        if (type == 7)
            thresh = 0x4000;
        if (type == 3) {
            thresh = ((int)a1->w2e << 6) >> 8;
            thresh = thresh * thresh;
        }

        if (dist < thresh) {
            fn_418ae0(obj, 0x25, 0);
        }
    }
}
