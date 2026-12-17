/*
 * Probe candidate for 0x00438150 (225 B code / 240 B span, TU 19)
 */

typedef struct Obj {
    unsigned char pad0[0x20];
    int field_20;
    unsigned char pad24[0x1F4];
    short field_218;
    short pad21A;
    short field_21C;
    unsigned char pad21E[0x2E];
    int field_24C;
    unsigned char pad250[0x30];
    int field_280;
    unsigned char pad284[0x10];
    int field_294;
    unsigned char pad298[0x2A];
    short field_2C2;
    unsigned char pad2C4[0x2E];
    unsigned char field_2F2;
    unsigned char field_2F3;
} Obj;

extern int g_004c6538;
extern short g_00a37c8c;

extern void __fastcall fn_42f720(Obj *obj, int a2);
extern void __fastcall fn_424b60(int a1, int a2, int a3, int a4);
extern void __fastcall fn_44bde0(Obj *obj);
extern void __fastcall fn_40bb70(Obj *obj);
extern void __fastcall fn_4338e0(Obj *obj, int a2, int a3, int a4, int a5);
extern void __fastcall fn_433780(Obj *obj, int a2, int a3);
extern void __fastcall fn_42e740(int a1, int a2, int a3, int a4);

void __fastcall t_438150(Obj *obj)
{
    if (obj->field_2F2 == 0x0E) {
        fn_42f720(obj, 0);
        fn_424b60((int)obj, 0x27, 0, 0);
        return;
    }

    if (obj->field_24C & 0x20000000) {
        goto tail;
    }

    {
        int v24c;
        int v294;
        int v20;

        fn_44bde0(obj);
        fn_40bb70(obj);

        v24c = obj->field_24C;
        v294 = obj->field_294;
        v20 = obj->field_20;
        v24c |= 0x20000000;
        v294 |= 0x02000000;
        obj->field_2C2 = 0;
        obj->field_24C = v24c;
        obj->field_294 = v294;
        obj->field_280 = g_004c6538;

        fn_4338e0(obj, v20, 0x4000, 0, 0x1F00);
        fn_433780(obj, 0x4000, 0x1F00);
        fn_42e740((int)g_00a37c8c, 0x2666, 2, 0);
        fn_424b60(0, 0x15, 0, (int)obj->field_2F3);
    }

tail:
    obj->field_21C = 0;
    obj->field_218 = 0;
}
