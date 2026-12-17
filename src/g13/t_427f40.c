#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES (r_427f40 / TU 13):
 * - Spawns up to 3 type-0x14 spark/projectile sub-objects from parent `self`
 *   when `self->life != 0`.
 */

typedef struct Spark427f40 {
    short alive;
    char  pad02[0x06];
    void *ctx;
    int   field_0c;
    char  pad10[0x04];
    short x;
    short y;
    short z;
    char  pad1a[0x02];
    short angleA;
    short angleB;
    short angleC;
    char  pad22[0x02];
    short offX;
    short offY;
    short offZ;
    char  pad2a[0x02];
    short scaleX;
    short scaleY;
    short scaleZ;
    char  pad32[0x06];
    short field_38;
    char  pad3a[0x02];
    short field_3c;
    short life;
    int   field_40;
    int   timer;
} Spark427f40;

typedef struct Ctx427f40 {
    char  pad00[0x30];
    void *ptrs[1];
} Ctx427f40;

typedef struct Work427f40 {
    int out[4];
    short mat[10];
    int z[3];
} Work427f40;

typedef struct Self427f40 {
    short field_00;
    char  pad02[0x02];
    short idxA;
    short idxB;
    Ctx427f40 *ctx;
    char  pad0c[0x1e];
    short field_2a;
    char  pad2c[0x0c];
    short field_38;
    char  pad3a[0x02];
    short field_3c;
    short life;
} Self427f40;

extern void __fastcall fn_40c460(void *src, void *dst);
extern int __fastcall fn_418dd0(void);
extern int __fastcall fn_41ae90(int dx, int dy);
extern Spark427f40 *__fastcall fn_424b60(void *obj, int type, int a, int b);
extern int __fastcall fn_441530(int flags);
extern void __fastcall fn_458650(const short *angles, short *mat);
extern void __fastcall fn_458780(const short *mat, const short *vec, int *out);

extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;

void __fastcall t_427f40(Self427f40 *self) {
    int i;
    int idxA;
    int idxB;
    Ctx427f40 *ctx;
    Self427f40 *saved;
    Work427f40 w;

    saved = self;
    ctx = saved->ctx;
    idxA = saved->idxA;
    idxB = saved->idxB;

    if (saved->life == 0) {
        return;
    }

    for (i = 0; i < 3; i++) {
        Spark427f40 *p;
        p = fn_424b60(0, 0x14, 0, 0);
        if (p != 0) {
            short offset;
            short lifetime;

            p->ctx = ctx;
            p->field_0c = 0;
            p->field_3c = saved->field_2a;
            if (saved->field_38 == 10) {
                p->field_38 = 1;
                saved->field_38 = 0;
            } else {
                p->field_38 = 0;
                saved->field_38++;
            }

            fn_40c460(ctx->ptrs[idxA], &p->x);
            fn_40c460(ctx->ptrs[idxB], &p->offX);

            p->angleC = 0;
            p->field_40 = (i & 1) << 10;
            p->angleA = 0;
            p->angleB = (short)(fn_41ae90((short)p->x - (short)p->offX,
                                          (short)p->z - (short)p->offZ) - 0x400);

            fn_458650(&p->angleA, w.mat);

            w.z[2] = 0;
            w.z[1] = 0;
            w.z[0] = 0;

            offset = (fn_418dd0() & 0x1f) + 0x2bc;
            lifetime = (fn_418dd0() & 0x1f) + 0x64;

            p->scaleZ = (short)lifetime;
            p->scaleY = (short)lifetime;
            p->scaleX = (short)lifetime;

            p->offX = (short)offset;
            p->offY = 0;
            p->offZ = 0;

            fn_458780(w.mat, &p->offX, w.out);

            lifetime = (fn_418dd0() & 7) + 0x14;
            p->life = (short)lifetime;

            p->offX = (short)(w.out[0] / lifetime);
            p->offY = (short)(w.out[1] / lifetime);
            p->offZ = (short)(w.out[2] / lifetime);

            g_00a2d880 = (short)p->x;
            g_00a2d884 = (short)p->y;
            g_00a2d888 = (short)p->z;

            p->x = (short)(p->x + p->offX);
            p->y = (short)(p->y + p->offY);
            p->z = (short)(p->z + p->offZ);

            g_00a2d890 = (short)p->x;
            g_00a2d894 = (short)p->y;
            g_00a2d898 = (short)p->z;

            if (fn_441530(8) != 0) {
                p->x = (short)g_00a2d880;
                p->y = (short)g_00a2d884;
                p->z = (short)g_00a2d888;
            }

            p->timer = 0x3e2800;
        } else {
            saved->field_3c--;
        }
    }

    saved->life--;
}
