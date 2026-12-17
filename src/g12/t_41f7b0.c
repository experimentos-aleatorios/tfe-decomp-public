/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0041f7b0 (1072 B span, TU 12, GAME).
 * MSVC 5.0 SP3 /Gr /O2, __fastcall.  Gathers up to 8 AABB extents from two
 * sub-object lists, then walks every sub part of the target, every box of
 * each part, and tests AABB overlap against the gathered list; on the first
 * overlap it dispatches fn_4302d0 and returns.
 */
#include <stddef.h>
#include <stdlib.h>
#pragma intrinsic(abs)

typedef struct Obj Obj;
typedef struct Sub Sub;
typedef struct SubHdr SubHdr;
typedef struct Box Box;
typedef struct SB SB;

struct Sub {
    unsigned char pad0[4];
    Sub *next;                     /* 0x04 */
    unsigned char pad08[0x30];
    void *p38;                     /* 0x38 : -> SubHdr  */
    void *p3c;                     /* 0x3c : -> Box[]   */
    unsigned char pad40[6];
    unsigned char idx46;           /* 0x46 */
};

struct SubHdr {
    unsigned char pad0[6];
    unsigned char count;           /* 0x06 */
};

struct Box {
    int x;
    int y;
    int z;
    short r;
    short pad0e;
};

struct SB {                        /* short AABB corner */
    short x;
    short y;
    short z;
    short pad;
};

struct Obj {
    unsigned char pad000[0x18];
    Obj *target;                   /* 0x18 */
    unsigned char pad01c[0x14];
    Sub *sub30[0x30];              /* 0x30 */
    short flag_f0[0x30];           /* 0xf0 */
    unsigned char pad150[0xa8];
    void *field1f8;                /* 0x1f8 */
    void *field1fc;                /* 0x1fc */
    unsigned char pad200[0x48];
    unsigned int f248;             /* 0x248 */
    unsigned int f24c;             /* 0x24c */
    unsigned int f250;             /* 0x250 */
    unsigned char pad254[0x10];
    int radius264;                 /* 0x264 */
    unsigned char pad268[0x2c];
    unsigned int f294;             /* 0x294 */
    unsigned char pad298[0x1e];
    short f2b6;                    /* 0x2b6 */
    unsigned char pad2b8[8];
    short f2c0;                    /* 0x2c0 */
    unsigned char pad2c2[0x43];
    unsigned char b305;            /* 0x305 */
    unsigned char pad306[3];
    unsigned char b309;            /* 0x309 */
};

extern unsigned int *g_004b5c58;
extern unsigned short g_00a5c7b4;

int __fastcall fn_42f060(Obj *a, Obj *b);
void __fastcall fn_4302d0(Sub *arg0, Obj *self, Obj *other, Box *src,
                          int a3, int a4, int off);

void __fastcall t_41f7b0(Obj *self)
{
    Obj *target;
    Sub *n1;
    Sub *n2;
    Box *box;
    int i, j, m;
    int boxCount = 0;
    int count;
    int count2;
    int flag;
    SB hi[8];
    SB lo[8];

    if ((*g_004b5c58 & 0x202000) != 0)
        return;
    target = self->target;
    if (target == 0)
        return;
    if (((unsigned char)target->f248 & 1) != 0) {
        if ((target->f294 & 0x20000) != 0)
            return;
        if ((g_00a5c7b4 & 0x50) != 0)
            return;
    }
    if (abs(self->f2b6 - target->f2b6) > self->f2c0)
        return;
    if ((target->f248 & 0x40000) == 0)
        return;
    if (target->b305 == 0x10)
        return;
    if (target->b305 == 0x11)
        return;
    if (target->b305 == 0x13)
        return;
    if (fn_42f060(target, self) > self->radius264 * self->radius264)
        return;

    n1 = (Sub *)self->field1f8;
    n2 = (Sub *)self->field1fc;
    do {
        if (n1 != 0) {
            if ((self->flag_f0[n1->idx46 - 1] & 0x1f00) == 0) {
                box = (Box *)n1->p3c;
                count = ((SubHdr *)n1->p38)->count;
                for (i = 0; i < count; i++, box++, boxCount++) {
                    if (boxCount == 8)
                        break;
                    lo[boxCount].x = (short)(box->x - box->r);
                    lo[boxCount].y = (short)(box->y - box->r);
                    lo[boxCount].z = (short)(box->z - box->r);
                    hi[boxCount].x = (short)(box->x + box->r);
                    hi[boxCount].y = (short)(box->y + box->r);
                    hi[boxCount].z = (short)(box->z + box->r);
                }
            }
        }
        if (n2 != 0) {
            if ((self->flag_f0[n2->idx46 - 1] & 0x1f00) == 0) {
                box = (Box *)n2->p3c;
                count2 = ((SubHdr *)n2->p38)->count;
                for (i = 0; i < count2; i++, box++, boxCount++) {
                    if (boxCount == 8)
                        break;
                    lo[boxCount].x = (short)(box->x - box->r);
                    lo[boxCount].y = (short)(box->y - box->r);
                    lo[boxCount].z = (short)(box->z - box->r);
                    hi[boxCount].x = (short)(box->x + box->r);
                    hi[boxCount].y = (short)(box->y + box->r);
                    hi[boxCount].z = (short)(box->z + box->r);
                }
            }
        }
        if (n1 != 0)
            n1 = n1->next;
        if (n2 != 0)
            n2 = n2->next;
    } while (n1 != 0 || n2 != 0);

    flag = target->f248 & 1;
    for (j = 0; j < 0x30; j++) {
        if (flag && j == 8)
            continue;
        n1 = target->sub30[j];
        if (n1 == 0)
            continue;
        box = (Box *)n1->p3c;
        if (box == 0)
            continue;
        count = ((SubHdr *)n1->p38)->count;
        for (i = 0; i < count; i++, box++) {
            for (m = 0; m < boxCount; m++) {
                if (hi[m].x >= box->x - box->r &&
                    lo[m].x <= box->x + box->r &&
                    hi[m].y >= box->y - box->r &&
                    lo[m].y <= box->y + box->r &&
                    hi[m].z >= box->z - box->r &&
                    lo[m].z <= box->z + box->r) {
                    if (self->b309 >= 0x29 && self->b309 <= 0x33)
                        fn_4302d0(n1, target, self, box, 0, 0, self->b309 - 0x29);
                    return;
                }
            }
        }
    }
}
