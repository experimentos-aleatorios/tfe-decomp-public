/*
 * probes/r_42ebf0/cand.c -- Clean C reconstruction of 0x0042ebf0 (298 B code / 304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042ebf0..0x0042ed1a (TU 14, GAME).
 * - Semantics (steering helper for one actor slot):
 *     1. dx = slot body X - camera X (g_00a5c660)
 *        dz = slot body Z + camera Y (g_00a5c664)
 *     2. heading = fn_41ae90(dx, dz) rotated by the camera yaw
 *        (0x400 - g_00a5c66a) and masked into a 12-bit angle.
 *     3. The angle is normalised twice: first into (-0x800, 0x7FF], then
 *        folded to the unsigned magnitude range [0, 0x800].
 *     4. dist  = fn_41ae40(dx*dx + dz*dz)  (isqrt of squared distance)
 *        turn  = fn_42e9c0(slot flags, dist)  (per-frame turn rate)
 *        step  = turn * magnitude / 2048      (0x800 = "on heading")
 *     5. Slots flagged 0x0002:
 *          - with 0x0004 set: turn at the fixed full rate 0x2666 both ways;
 *          - otherwise, if further than 0x960 units: hand off to
 *            fn_42e5c0(0, index) (release the slot) and return.
 *        All other cases split the turn rate: fn_42e8f0(index, step, turn-step).
 * - In : ecx = short slot index into g_00a37260[24] (stride 0x14).
 * - Out: none.
 * - Entry layout: +0x00 slot/flags object, +0x04 body object (x @ +0x0C,
 *   z @ +0x10), +0x0C active short.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 298/298 B code (304 B span), 0 differing bytes.
 */

typedef struct Slot {
    unsigned char pad00[8];
    unsigned short flags;   /* +0x08 */
} Slot;

typedef struct Body {
    unsigned char pad00[0x0C];
    short x;                /* +0x0C */
    unsigned char pad0E[2];
    short z;                /* +0x10 */
} Body;

typedef struct Entry {
    Slot *slot;             /* +0x00 */
    Body *body;             /* +0x04 */
    unsigned char pad08[4];
    short active;           /* +0x0C */
    unsigned char pad0E[6];
} Entry;                    /* sizeof == 0x14 */

extern Entry g_00a37260[24];
extern short g_00a5c660;    /* camera X */
extern short g_00a5c664;    /* camera Y */
extern short g_00a5c66a;    /* camera yaw */

extern int __fastcall fn_41ae40(int sq);            /* isqrt */
extern int __fastcall fn_41ae90(int dx, int dz);    /* atan2 of 12-bit angle */
extern void __fastcall fn_42e5c0(int a, short index);
extern void __fastcall fn_42e8f0(int index, int turn, int rest);
extern int __fastcall fn_42e9c0(int flags, int dist);

void __fastcall t_42ebf0(short index)
{
    int i = index;
    int dx, dz;
    int angle, dist, turn, step;

    dx = (int)g_00a37260[i].body->x - (int)g_00a5c660;
    dz = (int)g_00a37260[i].body->z + (int)g_00a5c664;

    angle = fn_41ae90(dx, dz) + (0x400 - (int)g_00a5c66a);
    angle &= 0xFFF;
    if (angle <= -0x800)
        angle += 0x1000;
    else if (angle >= 0x7FF)
        angle -= 0x1000;

    if (angle > 0x800)
        angle = 0x1000 - angle;
    else if (angle < 0)
        angle = -angle;

    dist = fn_41ae40(dx * dx + dz * dz);
    turn = fn_42e9c0((int)g_00a37260[i].slot->flags, dist);
    step = turn * angle / 2048;

    if (g_00a37260[i].slot->flags & 0x0002) {
        if (g_00a37260[i].slot->flags & 0x0004) {
            fn_42e8f0(i, 0x2666, 0x2666);
            return;
        }
        if (dist > 0x960) {
            fn_42e5c0(0, index);
            return;
        }
    }

    fn_42e8f0(i, step, turn - step);
}
