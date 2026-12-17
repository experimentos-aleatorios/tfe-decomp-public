#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES:
 * r_4382b0 (PC.EXE @ 0x004382b0, 750 B code / 752 B span, TU 19 GAME)
 * __fastcall, ecx=self. Scans up to 64 entries of g_00a2d338 backwards,
 * range-checks tile coordinates against a 10x10 box around self, and
 * dispatches on entry type. Returns 1 on a handled hit, else 0.
 */
#pragma intrinsic(abs)

typedef struct Rec450500 {
    unsigned short type;      /* +0x00 */
    unsigned short flags;     /* +0x02 */
    unsigned char pad04[0x10];
    short x;                  /* +0x14 */
    short y;                  /* +0x16 */
    short z;                  /* +0x18 */
    unsigned char pad1A[0x14];
    short radius;             /* +0x2E */
    unsigned char pad30[0x18];
} Rec450500;

typedef struct Obj4382B0 {
    unsigned char pad000[0x200];
    int field_200;
    unsigned char pad204[4];
    int field_208;
    unsigned char pad20C[0x3C];
    unsigned int field_248;
    unsigned char pad24C[8];
    int field_254;
    unsigned char pad258[0x5E];
    short field_2B6;
    unsigned char pad2B8[8];
    short field_2C0;
    unsigned char pad2C2[0x28];
    unsigned char field_2EA;
    unsigned char field_2EB;
    unsigned char pad2EC[0x19];
    unsigned char field_305;
} Obj4382B0;

extern int __fastcall fn_4306e0(Obj4382B0 *a, Obj4382B0 *b, int off, int *out);
extern void __fastcall fn_438150(Obj4382B0 *obj);
extern void __fastcall fn_438240(Obj4382B0 *self);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_4302d0(int arg0, Obj4382B0 *self, int other, int src, int a3, int a4, int off);
extern void * __fastcall fn_424b60(void *obj, int type, int a, int b);

extern Rec450500 g_00a2d338[];
extern short g_00a37c6c;

int __fastcall t_4382b0(Obj4382B0 *self)
{
    Obj4382B0 *selfp;
    int threshold;
    int count;
    int out;
    long left;
    long right;
    long top;
    long bottom;
    int selfX;
    int selfY;
    Rec450500 *p;
    unsigned short flags;
    unsigned short type;
    int dx;
    int dy;
    int tileX;
    int tileY;
    int dist2;
    int rc;

    selfp = self;
    p = g_00a2d338;
    left = self->field_2EA - 5;
    selfX = self->field_200 >> 8;
    top = self->field_2EB - 5;
    selfY = self->field_208 >> 8;
    right = left + 10;
    bottom = top + 10;

    for (count = 0x3F; count >= 0; count--, p--) {
        flags = p->flags;
        if (flags == 0) continue;

        if (selfp->field_248 & 1) {
            if ((short)(flags & 0x400)) continue;
        }
        if (!(selfp->field_248 & 1)) {
            if (!(short)(flags & 0x400)) continue;
        }
        if (flags & 2) continue;

        dx = -(int)p->x;
        dy = (int)p->z;
        tileX = dx / 512;
        tileY = dy / 512;

        if (tileX < left) continue;
        if (tileX > right) continue;
        if (tileY < top) continue;
        if (tileY > bottom) continue;

        type = p->type;
        if (type != 5 && type != 3) {
            if (abs(p->y + selfp->field_2B6) >= selfp->field_2C0) continue;
        }

        dist2 = (selfX - dx) * (selfX - dx) + (selfY - dy) * (selfY - dy);

        if (type == 0 || type == 1 || type == 2) {
            if (type == 0) threshold = 0x10000;
            if (type == 1) threshold = 0x57E4;
            if (type == 2) threshold = 0x10000;
            fn_4306e0(selfp, 0, 0xF, &out);
            if (dist2 < threshold) {
                p->flags = 0;
                fn_42e740((int)g_00a37c6c, 0x2666, 2, 0);
                fn_424b60(&p->x, 6, selfp->field_254, 0);
                if (!out) goto out;
                fn_4302d0(0, selfp, 0, 0, 0, 0, 0xF);
                goto out;
            }
        } else if (type == 5 || type == 3) {
            threshold = ((int)p->radius << 6) >> 8;
            if (dist2 < threshold * threshold) {
                if (p->type == 5) {
                    fn_4306e0(selfp, 0, 0xF, &out);
                    fn_438150(selfp);
                } else {
                    if (selfp->field_305 == 0x10 || selfp->field_305 == 0x11 ||
                        selfp->field_305 == 0x13)
                        goto out;
                    fn_4306e0(selfp, 0, 0xF, &out);
                    if (!out) goto out;
                    fn_4302d0(0, selfp, 0, 0, 0, 0, 0xF);
                    return 1;
                }
                rc = 1;
                goto out;
            }
        } else if (type == 7) {
            if (dist2 < 0x10000) {
                fn_438240(selfp);
                return 1;
            }
        }
    }

    rc = 0;
    goto done;
out:
    rc = 1;
done:
    return rc;
}
