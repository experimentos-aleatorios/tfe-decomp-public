#include <stdlib.h>

typedef struct ValueOwner {
    char pad00[0x200];
    int field200;
    int field204;
    int field208;
} ValueOwner;

typedef struct Node {
    unsigned char pad0[0x18];
    struct Node *next;
    unsigned char pad1[0x200 - 0x1c];
    int field200;
    int field204;
    int field208;
    unsigned char pad20c[0x294 - 0x20c];
    unsigned int field_294;
    unsigned char pad298[0x2e8 - 0x298];
    unsigned short field_2e8;
    unsigned char pad2ea[0x2f2 - 0x2ea];
    unsigned char field_2f2;
    unsigned char pad2f3[0x305 - 0x2f3];
    unsigned char field_305;
    unsigned char field_306;
    unsigned char pad307[1];
    unsigned char field_308;
    unsigned char field_309;
    unsigned char field_30a;
} Node;

extern short g_004c6558;
extern ValueOwner *g_004c6560;
extern int g_00a2d880, g_00a2d884, g_00a2d888;
extern int g_00a2d890, g_00a2d894, g_00a2d898;

int __fastcall fn_41ad00(Node *owner);
int __fastcall fn_41ae90(int dx, int dy);
void __fastcall fn_4206f0(Node *p);
int __fastcall fn_441530(int a);
int __fastcall fn_44bed0(short b, short a, int c, int d);

int __fastcall t_420ee0(Node *self)
{
    short val;
    int score;
    int dx, dy, distsq, angle, scaled;
    unsigned int flags;

    val = 30;
    if (g_004c6558 == 13)
        return 0;

    dx = self->field200 - g_004c6560->field200;
    dy = self->field208 - g_004c6560->field208;
    dx >>= 8;
    dy >>= 8;
    distsq = dx * dx + dy * dy;

    score = fn_41ad00(self);
    angle = fn_41ae90(dx, dy) << 4;
    angle -= 0x8000;

    if (self->field_2f2 == 0x24)
        val = 0x5a;

    scaled = (val << 15) / 180;

    if (!fn_44bed0((short)score, (short)angle, scaled, distsq)) {
        fn_4206f0(self);
        return 0;
    }

    if (self->field_2f2 != 0x24 &&
        abs(self->field204 - g_004c6560->field204) > 0xc80) {
        fn_4206f0(self);
        return 0;
    }

    g_00a2d880 = -self->field200 >> 8;
    g_00a2d884 = self->field204 >> 4;
    g_00a2d888 = self->field208 >> 8;
    g_00a2d890 = -g_004c6560->field200 >> 8;
    g_00a2d894 = g_004c6560->field204 >> 4;
    g_00a2d898 = g_004c6560->field208 >> 8;

    if (fn_441530(4)) {
        fn_4206f0(self);
        return 0;
    }

    flags = self->field_294;
    self->field_305 = 0;
    self->field_306 = 0;
    self->field_30a = 0;
    self->field_309 = 0x40;
    self->field_308 = 0x7f;
    self->field_294 = flags & ~0x10u;
    self->field_2e8 &= 0xff40u;
    self->next->field_2e8 &= 0xffdfu;
    return 1;
}
