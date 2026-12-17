/*
 * src/g13/t_429de0.c -- reconstruction of 0x00429de0 (376 B code / 384 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00429de0 (TU 13, GAME).
 * - Semantics: spawns/initializes a spark/projectile particle in g_00a6aa00[],
 *   rotating its local offset vector by parent orientation angles and computing
 *   initial world position, angles, life, and timer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct T458630 {
    char pad0[0x14];
    int field14;
    int field18;
    int field1c;
} T458630;

typedef struct TCtx {
    char pad0[0x20];
    int field20;
} TCtx;

typedef struct SVECTOR {
    short x, y, z;
    short pad;
} SVECTOR;

typedef struct TSpark {
    short alive;         /* +0x00 */
    char pad02[0x06];
    TCtx *ctx;           /* +0x08 */
    char pad0c[0x08];
    short x;             /* +0x14 */
    short y;             /* +0x16 */
    short z;             /* +0x18 */
    char pad1a[0x04];
    short angleA;        /* +0x1e */
    short angleB;        /* +0x20 */
    char pad22[0x02];
    short offX;          /* +0x24 */
    short offY;          /* +0x26 */
    short offZ;          /* +0x28 */
    char pad2a[0x14];
    short life;          /* +0x3e */
    int timer;           /* +0x40 */
} TSpark;

extern T458630 g_00a5c680;
extern void __fastcall fn_4585e0(T458630 *p);
extern void __fastcall fn_458630(T458630 *p);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_40cff0(int x);
extern void __fastcall fn_426fc0(SVECTOR *a, SVECTOR *b, int, int, int, int);

void __fastcall t_429de0(TSpark *s)
{
    SVECTOR base;
    SVECTOR tip;

    s->timer -= 0x10c;
    if (s->ctx->field20 == 0 || s->timer < 0) {
        s->alive = 0;
        return;
    }

    fn_4585e0(&g_00a5c680);
    fn_458630(&g_00a5c680);

    s->life--;

    s->offX += (short)((fn_40d010(s->angleA) * 140) >> 14);
    s->offZ += (short)((fn_40cff0(s->angleA) * 140) >> 14);
    if (fn_40cff0(s->angleB) != 0) {
        int den = fn_40cff0(s->angleB);
        s->offY += (short)((fn_40d010(s->angleB) * 140) / den);
    }

    tip.x = base.x = s->x - s->offX;
    base.y = s->offY;
    base.y += s->y;
    tip.y = base.y;
    tip.z = base.z = s->z + s->offZ;

    tip.x -= (short)((fn_40d010(s->angleA) * 128) >> 14);
    tip.z += (short)((fn_40cff0(s->angleA) * 128) >> 14);
    if (fn_40cff0(s->angleB) != 0) {
        int den = fn_40cff0(s->angleB);
        tip.y += (short)((fn_40d010(s->angleB) * 128) / den);
    }

    fn_426fc0(&base, &tip, 3, 3, 5, 5);
}
