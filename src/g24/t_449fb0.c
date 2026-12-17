/* PORT NOTES */
#include <stddef.h>
#include <stdlib.h>

typedef struct Entity {
    char pad0[0x20];
    void *field_20;
    char pad24[0xc8];
    int field_ec;
    char padf0[0x5e];
    unsigned char field_14e;
    char pad14f[0x99];
    int field_1e8;
    char pade1c[0x14];
    int field_200;
    int field_204;
    int field_208;
    char pad20c[0xc];
    short field_218;
    short field_21a;
    short field_21c;
    char pad21e[0x26];
    int field_244;
    unsigned int field_248;
    unsigned int field_24c;
    unsigned int field_250;
    char pad254[0x48];
    short field_29c;
    short field_29e;
    char pad2a0[0x4a];
    unsigned char field_2ea;
    unsigned char field_2eb;
} Entity;

extern int g_004c651c;
extern Entity *g_00a2d660[];
extern void *g_004c6560;
extern short g_00a68fc2;

extern void __fastcall fn_41df30(Entity *obj);
extern void __fastcall fn_433780(Entity *obj, int a, int b);
extern void __fastcall fn_4341d0(Entity *obj);
extern void __fastcall fn_446e90(Entity *obj, void *a, int b);
extern void __fastcall fn_4471b0(Entity *obj, int a, int b);
extern int __fastcall fn_4412f0(Entity *obj, int x, int z, int *out);
extern void __fastcall fn_44b650(Entity *obj, int *out, int b);
extern void __fastcall fn_449580(Entity *obj);
extern void __fastcall fn_449e40(Entity *obj);

void __fastcall t_449fb0(void)
{
    int i;
    Entity *obj;
    int out[4];

    for (i = 0; i < g_004c651c; i++) {
        obj = g_00a2d660[i];
        if (!(obj->field_248 & 0x40000))
            continue;
        if (obj->field_24c & 0x20000000)
            continue;
        if (obj->field_250 & 0x2000)
            continue;

        fn_41df30(obj);
        {
            int vx = (short)obj->field_218;
            int vy = (short)obj->field_21c;
            int speed2 = vx * vx + vy * vy;

            if (speed2 > 0x10000000) {
                obj->field_21c = 0;
                obj->field_218 = 0;
            }
            obj->field_200 += (short)obj->field_218;
            obj->field_208 -= (short)obj->field_21c;
            obj->field_204 -= (short)obj->field_21a;
            obj->field_29c = (short)(obj->field_200 >> 8);
            obj->field_29e = (short)(obj->field_208 >> 8);
        }
    }

    for (i = 0; i < g_004c651c; i++) {
        obj = g_00a2d660[i];
        if (!(obj->field_248 & 0x40000))
            continue;
        obj->field_2ea = (unsigned char)((obj->field_200 >> 8) / 512);
        obj->field_2eb = (unsigned char)((obj->field_208 >> 8) / 512);
        if (*((unsigned char *)g_004c6560 + 0x2f2) < 2 &&
            (obj->field_24c & 0x80000) &&
            g_00a68fc2 == 1)
            fn_449e40(obj);
    }

    for (i = 0; i < g_004c651c; i++) {
        obj = g_00a2d660[i];
        if (!(obj->field_248 & 0x40000))
            continue;
        if (obj->field_24c & 0x20000000)
            fn_433780(obj, 0x4000, 0x1f00);
        else
            fn_433780(obj, 0x81, 0x5f00);
        if (obj->field_24c & 0x21000000)
            fn_4341d0(obj);
        if ((obj->field_248 & 0x20000000) && (obj->field_248 & 0x40))
            fn_449580(obj);
        if (obj->field_24c & 0x10)
            continue;
        if (!(obj->field_250 & 0x2000000))
            continue;
        fn_446e90(obj, obj->field_20, obj->field_244);
        if (obj->field_ec != 0 && (obj->field_14e & 1))
            fn_4471b0(obj, obj->field_ec, obj->field_244);
        if (obj->field_248 & 0x12000000)
            continue;
        if (obj->field_248 & 0x002a0000)
            continue;
        if (obj->field_250 & 0x2000)
            continue;
        if (fn_4412f0(obj, obj->field_200 >> 8, obj->field_208 >> 8, out))
            fn_44b650(obj, out, obj->field_244);
    }
}
