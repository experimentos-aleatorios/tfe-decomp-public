#include <stddef.h>

/* PORT NOTES:
 * Target: PC.EXE VA 0x0041fbe0..0x004201c0 (TU 12, GAME).
 * Broad-phase / sub-part collision query for the player object:
 *   1. early out on global flags / player state keys,
 *   2. gather up to 8 AABB (+owner Box) from two sub-object lists,
 *   3. for each nearby object, each of its 0x30 sub parts, each of its boxes,
 *      test AABB overlap against the gathered list,
 *   4. on the first overlap: resolve a hit box, then dispatch sound/effect
 *      helpers keyed on the player's 0x309/0x30a codes and finally return.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 * Verified against PC.EXE VA 0x0041fbe0 (TU 12, GAME).
 */

typedef struct Obj Obj;
typedef struct Sub Sub;

struct Sub {
    unsigned char pad0[0x38];
    void *p38;                     /* -> SubHdr */
    void *p3c;                     /* -> Box[]  */
};

typedef struct SubHdr {
    unsigned char pad0[6];
    unsigned char count;           /* number of boxes */
} SubHdr;

typedef struct Box {
    int x;
    int y;
    int z;
    short r;
    short pad0e;
} Box;

typedef struct SB {                /* short AABB corner */
    short x;
    short y;
    short z;
    short pad;
} SB;

struct Obj {
    unsigned char pad000[0x30];
    Sub *sub30[0x30];              /* 0x030 : sub-part pointers        */
    short flag_f0[0x30];            /* 0x0f0 : per sub-part flags       */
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
    unsigned char pad298[0x50];
    unsigned char b2e8;            /* 0x2e8 */
    unsigned char pad2e9[9];
    unsigned char id2f2;           /* 0x2f2 */
    unsigned char pad2f3[0xd];
    unsigned char b300;            /* 0x300 */
    unsigned char b301;            /* 0x301 */
    unsigned char pad302[3];
    unsigned char b305;            /* 0x305 */
    unsigned char pad306[3];
    unsigned char b309;            /* 0x309 */
    unsigned char b30a;            /* 0x30a */
};

extern unsigned int *g_004b5c58;
extern int g_004c651c;
extern Obj *g_004c6560;
extern Obj *g_00a2d660[];

extern int __fastcall fn_41f0d0(Obj *p, int code);
extern int __fastcall fn_42f060(Obj *a, Obj *b);
extern void __fastcall fn_4302d0(Sub *arg0, Obj *self, Obj *other,
                                 Box *src, int a3, int a4, int off);
extern int __fastcall fn_433cc0(Obj *a, Box *b, int c, int d);
extern int __fastcall fn_458320(Obj *o);

void __cdecl t_41fbe0(void)
{
    Obj *self;
    Obj *obj;
    Sub *sub;
    Sub *sub2;
    Sub *os;
    Box *bp;
    Box *obp;
    Box *hitBox;
    int n, n2;
    int i, j, k, m;
    int boxCount;
    int hb;
    SB boxMax[8];
    Box *boxPtr[8];
    SB boxMin[8];

    hb = 0;
    boxCount = 0;
    self = g_004c6560;
    if ((*g_004b5c58 & 0x202000) != 0) return;
    if (self->b305 == 0x10) return;
    if (self->b305 == 0x11) return;
    if (self->b305 == 0x13) return;

    sub = (Sub *)fn_41f0d0(self, self->b301);
    if (sub == 0) {
        if (self->b301 == 9 || self->b301 == 0xa)
            sub = self->sub30[8];
        else
            sub = (Sub *)self->field1f8;
    }
    sub2 = (Sub *)fn_41f0d0(self, self->b300);
    if (sub2 == 0)
        sub2 = (Sub *)self->field1fc;

    if (sub != 0) {
        bp = (Box *)sub->p3c;
        n = ((SubHdr *)sub->p38)->count;
        for (i = 0; i < n; i++) {
            if (boxCount == 8) break;
            boxMin[boxCount].x = (short)(bp->x - bp->r);
            boxMin[boxCount].y = (short)(bp->y - bp->r);
            boxMin[boxCount].z = (short)(bp->z - bp->r);
            boxMax[boxCount].x = (short)(bp->x + bp->r);
            boxMax[boxCount].y = (short)(bp->y + bp->r);
            boxMax[boxCount].z = (short)(bp->z + bp->r);
            boxPtr[boxCount] = bp;
            bp++;
            boxCount++;
        }
    }

    if (sub2 != 0) {
        bp = (Box *)sub2->p3c;
        n2 = ((SubHdr *)sub2->p38)->count;
        for (i = 0; i < n2; i++, bp++, boxCount++) {
            if (boxCount == 8) break;
            boxMin[boxCount].x = (short)(bp->x - bp->r);
            boxMin[boxCount].y = (short)(bp->y - bp->r);
            boxMin[boxCount].z = (short)(bp->z - bp->r);
            boxMax[boxCount].x = (short)(bp->x + bp->r);
            boxMax[boxCount].y = (short)(bp->y + bp->r);
            boxMax[boxCount].z = (short)(bp->z + bp->r);
            boxPtr[boxCount] = bp;
        }
    }

    if (boxCount == 0) return;
    hitBox = 0;

    for (k = 0; k < g_004c651c; k++) {
        obj = g_00a2d660[k];
        if (fn_42f060(obj, self) < self->radius264 * self->radius264) {
            if ((obj->f248 & 0x32000000) == 0 &&
                (obj->f24c & 0x20000000) == 0 &&
                (obj->f250 & 0x3000) == 0) {
                for (j = 0; j < 0x30; j++) {
                    os = obj->sub30[j];
                    if (os != 0 && (obj->flag_f0[j] & 0x1f00) == 0) {
                        obp = (Box *)os->p3c;
                        if (obp != 0) {
                            n = ((SubHdr *)os->p38)->count;
                            for (i = 0; i < n; i++, obp++) {
                                for (m = 0; m < boxCount; m++) {
                                    if (boxMax[m].x >= obp->x - obp->r &&
                                        boxMin[m].x <= obp->x + obp->r &&
                                        boxMax[m].y >= obp->y - obp->r &&
                                        boxMin[m].y <= obp->y + obp->r &&
                                        boxMax[m].z >= obp->z - obp->r &&
                                        boxMin[m].z <= obp->z + obp->r) {
                                        if (obj->id2f2 == 0x15 || obj->id2f2 == 0x16)
                                            hb = fn_433cc0(obj, obp, j, 1);
                                        if (hb == 0) {
                                            if ((self->f24c & 0x2000) != 0) {
                                                hb = fn_433cc0(obj, obp, j, 1);
                                            } else if ((obj->b2e8 & 0x80) == 0) {
                                                if ((self->f294 & 0x4000000) != 0) {
                                                    hb = fn_433cc0(obj, obp, j, 1);
                                                } else if (fn_458320(obj) != 0 &&
                                                           (self->f294 & 0x10000000) != 0) {
                                                    hb = fn_433cc0(obj, obp, j, 1);
                                                }
                                            }
                                        }
                                        if (hb != 0)
                                            hitBox = boxPtr[m];
                                        if (self->b309 >= 0x29 && self->b309 <= 0x33)
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox,
                                                      self->b309 - 0x29);
                                        if (self->b30a >= 0x2a && self->b30a <= 0x34)
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox,
                                                      self->b30a - 0x2a);
                                        switch (self->b309) {
                                        case 0x3c: case 0x3d:
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox, 0xd); break;
                                        case 0x3e: case 0x3f:
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox, 0xe); break;
                                        case 0x38: case 0x39:
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox, 0xb); break;
                                        case 0x3a: case 0x3b:
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox, 0xc); break;
                                        case 0x52: case 0x53:
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox, 0x22); break;
                                        case 0x54:
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox, 0x27); break;
                                        }
                                        if (self->b309 >= 0x41 && self->b309 <= 0x50)
                                            fn_4302d0(os, obj, self, obp, hb, (int)hitBox,
                                                      self->b309 - 0x31);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
