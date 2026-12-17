/*
 * src/g11/t_415f50.c -- Clean C reconstruction of 0x00415f50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415f50..0x004160f0 (416 B span, TU 11, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

/*
 * probes/r_415f50/cand.c -- reconstruction of 0x00415f50
 */

typedef struct PadState PadState;
typedef struct Actor Actor;

struct PadState {
    unsigned char pad0[0x16];
    unsigned char holdA;   /* 0x16 */
    unsigned char holdB;   /* 0x17 */
};

struct Actor {
    PadState *pads;        /* 0x00 */
    unsigned char pad4[8];
    short x;               /* 0x0c */
    short pad0e;
    short y;               /* 0x10 */
    unsigned char pad12[0x12];
    int flags;             /* 0x24 */
    unsigned char pad28[4];
    unsigned char alive;   /* 0x2c */
    unsigned char pad2d;
    unsigned char gridX;   /* 0x2e */
    unsigned char gridY;   /* 0x2f */
};

extern Actor *g_00a312e4[432];

void __fastcall fn_418ae0(void *obj, int flags, int extra);
int __fastcall fn_41ae40(int x);

void __fastcall t_415f50(Actor *self)
{
    Actor **slot;
    Actor *other;
    int dx, dy, dist, gain;

    if (self->flags & 0x80) {
        self->flags |= 0x08000000;
        self->pads->holdA = 1;
    } else if (self->flags & 0x100) {
        self->flags |= 0x10000000;
        self->pads->holdB = 1;
    } else {
        return;
    }

    for (slot = g_00a312e4; (int)slot < (int)(g_00a312e4 + 432); slot++) {
        other = *slot;
        if (other == 0)
            continue;
        if (!(other->alive & 1))
            continue;
        if (other == self)
            continue;
        if (other->gridX < self->gridX - 1 || other->gridX > self->gridX + 1)
            continue;
        if (other->gridY < self->gridY - 1 || other->gridY > self->gridY + 1)
            continue;
        if (other->pads == 0)
            continue;

        dx = self->x - other->x;
        dy = self->y - other->y;
        dist = dx * dx + dy * dy;
        if (dist >= 0x10000)
            continue;

        if (other->flags & 0x80) {
            gain = fn_41ae40(dist) / 32;
            if (other->pads->holdA == 0 ||
                other->pads->holdA > self->pads->holdA + gain)
                other->pads->holdA = self->pads->holdA + gain;
            other->flags |= 0x08000000;
            fn_418ae0(other, 0x2d, 0);
        } else if (other->flags & 0x100) {
            gain = fn_41ae40(dist) / 32;
            if (other->pads->holdB == 0 ||
                other->pads->holdB > self->pads->holdB + gain)
                other->pads->holdB = self->pads->holdB + gain;
            other->flags |= 0x10000000;
            fn_418ae0(other, 0x2d, 0);
        } else {
            fn_418ae0(other, 0x25, 0);
        }
    }
}
