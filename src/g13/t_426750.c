/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00426750..0x004269e0 (TU 13, GAME, 650 B code / 656 B span).
 * - __fastcall, ecx=self. Spark/effect state machine: when the timer is 2
 *   and the animation phase is 6 it walks a short chain of spawned effects
 *   via fn_433a50, then advances the spark frame/timer counters, submits a
 *   colour to fn_425830, and (when the owning node is active) updates the
 *   tile colour/scale and re-arms the spark via fn_425720.
 * - BREAKTHROUGH: Using authentic int b + u16 flag on fn_425830 and placing
 *   the colour submission inside both arms of if (self->f40 == 2) lets
 *   MSVC 5.0 SP3 post-RA tail-merging (0x402b6e) collapse them into the single
 *   shared block at 0x004268bb while preserving 32-bit `and edx, ebx` and
 *   blocking the 0x41beb8 coalescing rotation.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Node Node;
typedef struct Tile Tile;
typedef struct TileInfo TileInfo;
typedef struct SubObj SubObj;
typedef struct Inner Inner;
typedef struct Spawn Spawn;
typedef struct WorldObj WorldObj;

struct TileInfo {
    char  pad00[0x0c];
    short f0c;              /* 0x0c */
};

struct Tile {
    char      pad00[0x3c];
    TileInfo *info;         /* 0x3c */
};

struct Node {
    char  pad00[0x20];
    int   f20;              /* 0x20 */
    char  pad24[0x0c];
    Tile *slot[0x30];       /* 0x30 */
    short tile[0x30];       /* 0xf0 */
    char  pad150[0xf8];
    int   f248;             /* 0x248 */
};

struct Inner {
    char  pad00[0x38];
    void *f38;              /* 0x38 */
};

struct SubObj {
    char   pad00[4];
    Inner *p04;             /* 0x04 */
};

struct Spawn {
    char pad00[0x46];
    u8   f46;               /* 0x46 */
};

struct WorldObj {
    short code;             /* 0x00 */
    short pad02;
    short x;                /* 0x04 */
    short y;                /* 0x06 */
    Node *owner;            /* 0x08 */
    char  pad0c[4];
    SubObj *f10;            /* 0x10 */
    short f14;              /* 0x14 */
    short f16;              /* 0x16 */
    short f18;              /* 0x18 */
    short link;             /* 0x1a */
    short f1c;              /* 0x1c */
    short f1e;              /* 0x1e */
    short f20;              /* 0x20 */
    char  pad22[0x0a];
    short f2c;              /* 0x2c */
    short f2e;              /* 0x2e */
    short f30;              /* 0x30 */
    char  pad32[4];
    short f36;              /* 0x36 */
    short f38;              /* 0x38 */
    short f3a;              /* 0x3a */
    short f3c;              /* 0x3c */
    short f3e;              /* 0x3e */
    int   f40;              /* 0x40 */
    int   f44;              /* 0x44 */
};

extern unsigned int *g_004b5c58;
extern Node *g_004c6560;
extern int g_00a2d7ec;
extern short g_00a5c66a;
extern short g_00a31b90[];

extern void __fastcall fn_40c460(void *a, void *b);
extern void *__fastcall fn_424b60(Node *ctx, int type, int a, int b);
extern void __fastcall fn_425720(WorldObj *self, int a2, int a3, int a4);
extern void __fastcall fn_425830(void *self, int b, u8 a1, u8 a2, u8 a3, u16 flag);
extern void *__fastcall fn_433a50(Node *ctx, u8 idx, int a, int b);

void __fastcall t_426750(WorldObj *self)
{
    Node *ctx = self->owner;
    Spawn *o;
    Tile *t;
    TileInfo *info;
    short idx;
    int v;
    short ax;

    if (self->f40 == 2) {
        if (self->f3e == 6) {
            o = fn_433a50(self->owner, (u8)self->y, 0x40, 0x1f40);
            if (o != 0) {
                if (o->f46 != 1)
                    fn_424b60(self->owner, 0x20, 0x808080, o->f46 - 1);
                o = fn_433a50(self->owner, o->f46 - 1, 0x40, 0x1f40);
                if (o != 0) {
                    if (o->f46 != 1)
                        fn_424b60(self->owner, 0x20, 0x808080, o->f46 - 1);
                    o = fn_433a50(self->owner, o->f46 - 1, 0x40, 0x1f40);
                    if (o != 0 && o->f46 != 1)
                        fn_424b60(self->owner, 0x20, 0x808080, o->f46 - 1);
                }
            }
        }

        self->f40 = 0;
        if (++self->f38 == 4) {
            if (self->f3c == 3) {
                if ((*g_004b5c58 & 0x600) == 0) {
                    idx = self->y;
                    ctx->tile[idx] &= 0xffbf;
                    self->code = 0;
                    return;
                }
                self->f3c = 0;
            }
            self->f3c++;
            self->f38 = 0;
        }

        if (self->f3c >= 2) {
            self->f3e++;
            if (self->f3e > 15)
                self->f3e = 15;
        } else if (self->f3a == 0) {
            if (self->f3e == 15)
                self->f3a = 1;
            else
                self->f3e++;
        } else {
            self->f3e--;
            if (self->f3e < 6)
                self->f3a ^= 1;
        }

        {
            int a = self->f38;
            int f = a;
            int b = ((f & 2) + 12) << 4;

            a = (a & 1) << 5;
            fn_425830(self->f10->p04->f38, b, a, 0x1f, 0x1f, (u16)self->x);
        }
    } else {
        int a = self->f38;
        int f = a;
        int b = ((f & 2) + 12) << 4;

        a = (a & 1) << 5;
        fn_425830(self->f10->p04->f38, b, a, 0x1f, 0x1f, (u16)self->x);
    }

    self->f40++;
    self->f36 = g_00a31b90[self->f3e];

    if (ctx->f20 != 0 && (ctx->f248 & 0x40000) != 0) {
        idx = self->y;
        ax = ctx->tile[idx];
        t = ctx->slot[idx];
        if (ax & 0x2000) {
            ctx->tile[idx] &= 0xffbf;
            self->code = 0;
            return;
        }
        info = t->info;
        v = 0x18;
        if (info != 0)
            v = info->f0c;
        if (v >= 0x20)
            v = 0x20;
        v = (v << 8) / 32;
        if (ctx->f248 & 1)
            v >>= 1;
        self->f2c = (short)v;
        self->f2e = (short)v;
        self->f30 = (short)v;
        fn_40c460(t, &self->f14);
        self->f1c = 0;
        self->f1e = 0x400 - g_00a5c66a;
        if (g_004c6560->f248 & 0x780000)
            self->f20 = 0x0800;
        else
            self->f20 = 0x0c00;
        fn_425720(self, g_00a2d7ec, self->f44, 0);
    }
}
