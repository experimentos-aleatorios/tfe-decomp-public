/*
 * src/g12/t_420750.c -- Clean C reconstruction of 0x00420750 (293 B code / 304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00420750..0x00420880 (TU 12, GAME).
 * - Semantics: Checks table2C[param] on self; if zero, clears field_309 and
 *   returns. Otherwise computes planar offset to player g_004c6560, tests
 *   cone/range via fn_41ad00 / fn_41ae90 / fn_44bed0 (calling fn_4206f0 on
 *   failure), then advances the 5-bit state bitmask in field_2e8, resets
 *   action/timer bytes, sets field_309 = param, and clears bit 0x20 on
 *   self->next->field_2e8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Node {
    unsigned char pad0[0x18];
    struct Node *next;
    unsigned char pad1a[0x2c - 0x1c];
    unsigned char *table2C;
    unsigned char pad1b[0x200 - 0x30];
    int pos200;
    unsigned char pad1c[0x208 - 0x204];
    int pos208;
    unsigned char pad1d[0x24c - 0x20c];
    unsigned int field_24c;
    unsigned int flags;
    unsigned char pad2[0x294 - 0x254];
    unsigned int field_294;
    unsigned char pad3[0x2e8 - 0x298];
    unsigned short field_2e8;
    unsigned char pad4[0x305 - 0x2ea];
    unsigned char field_305;
    unsigned char field_306;
    unsigned char pad6a;
    unsigned char field_308;
    unsigned char field_309;
    unsigned char field_30a;
    unsigned char field_30b;
} Node;

extern Node *g_004c6560;
extern int __fastcall fn_41ad00(Node *owner);
extern int __fastcall fn_41ae90(int x, int y);
extern int __fastcall fn_44bed0(short b, short a, int c, int d);
extern void __fastcall fn_4206f0(Node *p);

void __fastcall t_420750(Node *self, short param)
{
    int dx;
    int dy;
    int r1;
    int r2;
    int dist;
    int tmp;

    if (self->table2C[(int)param] == 0) {
        self->field_309 = 0;
        return;
    }

    {
        Node *other = g_004c6560;
        dx = (self->pos200 - other->pos200) >> 8;
        dy = (self->pos208 - other->pos208) >> 8;
    }

    r1 = fn_41ad00(self);
    r2 = fn_41ae90(dx, dy);
    tmp = r2 << 4;
    dist = dx * dx + dy * dy;

    if (fn_44bed0(r1, tmp - 0x8000, 0xAAA, dist) == 0) {
        fn_4206f0(self);
        return;
    }

    {
        unsigned short flags = self->field_2e8;
        if (flags & 1) {
            self->field_2e8 = (flags & 0xFFFE) | 2;
        } else if (flags & 2) {
            self->field_2e8 = (flags & 0xFFFD) | 4;
        } else if (flags & 4) {
            self->field_2e8 = (flags & 0xFFFB) | 8;
        } else if (flags & 8) {
            self->field_2e8 = (flags & 0xFFF7) | 0x10;
        } else {
            self->field_2e8 = flags | 1;
        }
        self->field_294 &= 0xFFFFFFE7;
        self->field_2e8 &= 0xFF5F;
        self->field_305 = 0;
        self->field_306 = 0;
        self->field_30a = 0;
        self->field_308 = 0x7F;
        self->field_309 = (unsigned char)param;
    }

    self->next->field_2e8 &= 0xFFDF;
}
