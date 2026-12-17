/* PORT NOTES
 * Target: PC.EXE VA 0x00423ca0..0x00423e40 (416 B span, TU 12).
 * __fastcall(ecx=obj, edx=sprite, stack unused, nodes). ret 8.
 */
#include <stddef.h>

typedef struct Object {
    unsigned char pad0[0x30];
    void *node[0x86];
    unsigned char byte248;
} Object;

typedef struct CamInfo {
    void *field0;
    void *field4;
} CamInfo;

typedef struct Camera {
    unsigned char pad0[0x200];
    int field200;
    int field204;
    int field208;
    unsigned char pad20c[0x2f3 - 0x20c];
    unsigned char field2f3;
} Camera;

typedef struct Vec3s { short x, y, z; } Vec3s;

typedef struct Sprite {
    short kind;
    short unk02;
    short field04;
    short field06;
    Object *owner;
    int field0c;
    CamInfo *cam;
    Vec3s v1;
    short unk1a;
    short field1c;
    short angle;
    short field20;
    short unk22;
    Vec3s v2;
    short unk2a;
    short field2c;
    short field2e;
    short field30;
    short unk32;
    short field34;
    short field36;
    short distY;
    short distXZ;
    short height;
    short field3e;
    int field40;
} Sprite;

extern Camera *g_00a3724c;
extern CamInfo *g_00a31a74;

extern void __fastcall fn_40c460(void *src, void *dst);
extern int __fastcall fn_41ad00(Object *o);
extern int __fastcall fn_41ae40(int x);
extern short __fastcall fn_44f5f0(void *a, int b);

void __fastcall t_423ca0(Object *obj, Sprite *p, int unused, unsigned int nodes)
{
    unsigned int i0 = nodes & 0xff;
    unsigned int i1 = (nodes >> 8) & 0xff;

    if (obj == 0) return;
    if (obj->node[i0] == 0) return;
    if (obj->node[i1] == 0) return;

    p->cam = g_00a31a74;
    if (g_00a31a74 == 0) return;

    p->kind = 0xc;
    p->owner = obj;
    p->field0c = 0;

    fn_40c460(obj->node[i1], &p->v2);
    fn_40c460(obj->node[i0], &p->v1);

    {
        short x1 = p->v1.x;
        short y1 = p->v1.y;
        short z1 = p->v1.z;
        p->v2.x = (short)(p->v2.x - x1);
        p->v2.y = (short)(y1 - p->v2.y);
        p->v2.z = (short)(z1 - p->v2.z);
    }

    if (g_00a3724c != 0 && (obj->byte248 & 1)) {
        Camera *cam = g_00a3724c;
        int dx, dy, dz;
        short x1b = p->v1.x;
        short y1b = p->v1.y;
        short z1b = p->v1.z;
        p->height = (short)(cam->field2f3 + 1);
        dx = (int)x1b + (cam->field200 >> 8);
        dy = (int)y1b - (cam->field204 >> 4);
        dz = (int)z1b - (cam->field208 >> 8);
        {
            int r = dx * dx + dz * dz;
            p->distXZ = (short)fn_41ae40(r);
        }
        p->distY = (short)fn_41ae40((int)p->distXZ * (int)p->distXZ + dy * dy);
    } else {
        p->height = 0;
    }

    {
        int t = (fn_41ad00(obj) >> 4) & 0xfff;
        int diff = 0xfffffc00 - t;
        p->field06 = -1;
        p->field04 = -1;
        p->angle = (short)(diff & 0xfff);
        p->field34 = 0;
        p->field20 = 0;
        p->field1c = 0;
    }
    {
        CamInfo **pci = &p->cam;
        CamInfo *ci = *pci;
        short c80 = 0x80;
        p->field3e = 0x78;
        p->field40 = 0x5a;
        p->field30 = c80;
        p->field2e = c80;
        p->field2c = c80;
        p->field36 = fn_44f5f0(ci->field4, 0);
    }

    (void)unused;
}
