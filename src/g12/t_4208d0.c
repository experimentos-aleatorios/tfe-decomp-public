/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x004208d0 (TU 12, 920 B / 928 B span)
 * __fastcall, ecx = Node* self.
 */
#include <stdlib.h>

typedef struct Node {
    unsigned char pad00[0x18];
    struct Node *next;
    unsigned char pad1c[0x30 - 0x1c];
    void *field30;
    unsigned char pad34[0x58 - 0x34];
    void *field58;
    unsigned char pad5c[0x60 - 0x5c];
    void *field60;
    void *field64;
    unsigned char pad68[0x200 - 0x68];
    int field200;
    unsigned char pad204[4];
    int field208;
    unsigned char pad20c[0x24c - 0x20c];
    unsigned int field24c;
    unsigned int flags250;
    unsigned char pad254[0x294 - 0x254];
    unsigned int field294;
    unsigned int field298;
    unsigned char pad29c[0x2e8 - 0x29c];
    unsigned short field2e8;
    unsigned char pad2ea[0x2f2 - 0x2ea];
    unsigned char field2f2;
    unsigned char pad2f3[0x305 - 0x2f3];
    unsigned char field305;
    unsigned char pad306[0x308 - 0x306];
    unsigned char field308;
    unsigned char field309;
    unsigned char field30a;
} Node;

typedef struct SVector { short x; short y; short z; short pad; } SVector;

extern Node *g_004c6560;
extern int g_00a2d880, g_00a2d884, g_00a2d888, g_00a2d890, g_00a2d894, g_00a2d898;
extern void __fastcall fn_40c460(void *obj, SVector *out);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_41ad00(void *owner);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_4201e0(int a);
extern void __fastcall fn_420630(Node *p);
extern void __fastcall fn_4206f0(Node *p);
extern int __fastcall fn_441530(int a);
extern int __fastcall fn_44bed0(short a, short b, int c, int d);

void __fastcall t_4208d0(Node *self)
{
    short val;
    SVector v2, v1;

    if (self->field2f2 == 0x0e) val = 30; else val = 20;

    {
        Node *other = g_004c6560;
        int dx = (self->field200 - other->field200) >> 8;
        int dy = (self->field208 - other->field208) >> 8;
        unsigned int angle = (unsigned short)fn_41ad00(self);
        int dist = fn_41ae90(dx, dy) << 4;
        int d2 = dx * dx + dy * dy;
        int scaled = (val << 15) / 180;
        dist = dist - 0x8000;
        if (fn_44bed0((short)angle, (short)dist,
                      scaled, d2) == 0) {
            fn_4206f0(self);
            return;
        }
    }

    {
        if (self->field58) fn_40c460(self->field58, &v1);
        else if (self->field64) fn_40c460(self->field64, &v1);
        else fn_40c460(self->field30, &v1);

    }
    {
        Node *n = self->next;
        if (n->field60) fn_40c460(n->field60, &v2);
        else if (n->field64) fn_40c460(n->field64, &v2);
        else fn_40c460(n->field30, &v2);

    }

    if (abs((int)v1.y - (int)v2.y) > 200) { fn_4206f0(self); return; }

    g_00a2d890 = v1.x; g_00a2d898 = v1.z;
    g_00a2d894 = v1.y; g_00a2d880 = v2.x; g_00a2d884 = v2.y; g_00a2d888 = v2.z;

    if (fn_441530(4) != 0) {
        if (self->flags250 & 0x40000) { fn_420630(self); return; }
        if (!(self->field24c & 0x40)) {
            int a = (int)(short)fn_41ad00(self) - 0x4000;
            int c;
            g_00a2d890 = (int)v1.x + (((int)(short)fn_40d010(a) * 200) >> 14);
            c = (int)(short)fn_40cff0(a);
            g_00a2d898 = (int)v1.z + ((c * 200) >> 14);
            g_00a2d894 = (int)v1.y;
            if (fn_441530(4) == 0) { self->field305 = 3; return; }
        }
        if (!(self->field24c & 0x80)) {
            int a = (int)(short)fn_41ad00(self) + 0x4000;
            int c;
            g_00a2d890 = (int)v1.x + (((int)(short)fn_40d010(a) * 200) >> 14);
            c = (int)(short)fn_40cff0(a);
            g_00a2d898 = (int)v1.z + ((c * 200) >> 14);
            g_00a2d894 = (int)v1.y;
            if (fn_441530(4) == 0) { self->field305 = 2; return; }
        }
        fn_4206f0(self);
        return;
    }

    if (self->field305 != 0) {
        switch (fn_4201e0(4)) {
        case 0: self->field30a = 0x2b; break;
        case 1: self->field30a = 0x2c; break;
        case 2: self->field30a = 0x2d; break;
        case 3: self->field30a = 0x2e; break;
        }
        self->field309 = 0; self->field308 = 0x7f;
        self->field294 &= 0xffffffe7; self->field298 &= 0xffffffe7;
    } else {
        switch (fn_4201e0(4)) {
        case 0: self->field309 = 0x2a; break;
        case 1: self->field309 = 0x2b; break;
        case 2: self->field309 = 0x2c; break;
        case 3: self->field309 = 0x2d; break;
        }
        self->field30a = 0; self->field308 = 0x7f;
        self->field294 &= 0xffffffe7;
    }
    self->field2e8 &= 0xff40;
    self->next->field2e8 &= 0xffdf;
}
