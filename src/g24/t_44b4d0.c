/* PORT NOTES:
 * Target: PC.EXE VA 0x0044b4d0 (TU 24 / GAME, 381 B code / 384 B span)
 * Function: t_44b4d0  __fastcall(self)
 *   Clears an "active" bit, validates the linked sub-objects, publishes the
 *   position globals, then rotates self toward the linked object by clamping
 *   the 16-bit angle difference and writing the finished flag.
 */

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

/* Base object layout shared by self and the object linked at self+0x18. */
typedef struct ValueOwner {
    char pad00[0x20];
    void *field20;
    char pad24[0x3c];
    void *field60;
    char pad64[0x19c];
    int field200;
    int field204;
    int field208;
} ValueOwner;

/* Small object reached through self->field24 (flags at +8). */
typedef struct Flags24 {
    char pad0[8];
    unsigned int flags;
} Flags24;

typedef struct Self {
    char pad00[0x18];
    ValueOwner *field18;
    char pad1c[8];
    Flags24 *field24;
    char pad28[0x38];
    void *field60;
    char pad64[0xa4];
    signed short field108;
    char pad109[0xf6];
    int field200;
    int field204;
    int field208;
} Self;

extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;

extern short g_00a2d580;
extern short g_00a2d582;
extern short g_00a2d584;

extern void __fastcall fn_40c460(void *e, SVector *out);
extern short __fastcall fn_41ad00(ValueOwner *owner);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_441530(int arg);

void __fastcall t_44b4d0(Self *self)
{
    SVector p2;
    SVector p1;
    Flags24 *flags;
    void *pos;
    int angle;
    int cur;
    int off;
    int diff;

    flags = self->field24;
    self->field108 &= ~0x08;
    pos = self->field60;
    if (!(flags->flags & 0x80000))
        return;
    if (!self->field18)
        return;
    if (!self->field18->field20)
        return;
    if (!self->field18->field60)
        return;

    g_00a2d884 = self->field204 >> 4;
    g_00a2d894 = self->field204 >> 4;
    g_00a2d880 = -(self->field200 >> 8);
    g_00a2d888 = self->field208 >> 8;
    g_00a2d890 = -(self->field18->field200 >> 8);
    g_00a2d898 = self->field18->field208 >> 8;

    if (fn_441530(4))
        return;

    fn_40c460(pos, &p1);
    fn_40c460(self->field18->field60, &p2);

    angle = fn_41ae90(p1.vx - p2.vx, p2.vz - p1.vz) << 4;
    cur = fn_41ad00((ValueOwner *)self);
    diff = (unsigned short)(angle - cur);
    if (diff <= -0x8000)
        diff += 0x10000;
    else if (diff >= 0x7fff)
        diff -= 0x10000;

    diff = (unsigned short)diff;
    if (diff > 0x4000 && diff < 0xc000) {
        if (diff > 0x8000)
            off = 0xc000;
        else
            off = 0x4000;
        angle = fn_41ad00((ValueOwner *)self) + off;
    }

    g_00a2d580 = 0x4000;
    g_00a2d582 = 0x4000;
    g_00a2d584 = (short)angle;
    self->field108 |= 0x08;
}
