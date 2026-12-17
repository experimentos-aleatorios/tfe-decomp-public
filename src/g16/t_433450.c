/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00433450 (TU 16). __fastcall(ecx=obj, edx=a2), 1 stack arg a3.
 */
typedef struct Obj433450 {
    unsigned char flags;
    unsigned char pad1[0x0F];
    int field_10;
    unsigned char pad14[0x08];
    short field_1c;
    short field_1e;
    short field_20;
} Obj433450;

extern short g_00a37c72;
extern void __fastcall fn_42e740(int slot, int a, int b, int c);

void __fastcall t_433450(Obj433450 *obj, int a2, int a3)
{
    short v;
    int x;
    int a3v;
    unsigned char al;
    unsigned char bl;
    int bli;

    v = obj->field_1e;
    obj->field_1c >>= 1;
    obj->field_20 >>= 1;
    v = (short)(-((int)v) >> 2);
    obj->field_1e = v;
    if (v == 0) {
        obj->flags |= 0x20;
    }

    x = obj->field_10 - (short)v;
    a3v = a3;
    x += 1000;
    x >>= 8;
    x = -x;
    do {
        x -= 16;
    } while (0);
    if (x <= a3v) {
        obj->flags |= 0x20;
    }
    if (x == a2) {
        obj->flags |= 0x20;
    }

    al = obj->flags;
    bl = al;
    al &= 0xF0;
    bli = bl + 1;
    bli &= 0x0F;
    al |= (unsigned char)bli;
    obj->flags = al;
    if (bli & 1) {
        fn_42e740((int)g_00a37c72, 0x2666 / bli, 2, 0);
    }
}
