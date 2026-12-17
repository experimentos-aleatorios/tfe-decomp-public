typedef struct Obj { unsigned char pad0[0x20]; unsigned int field_20; unsigned char pad24[8]; unsigned char flags_2c; unsigned char pad2d[3]; unsigned char field_30; } Obj;
int __fastcall t_4357a0(Obj *obj) {
    int v = obj->field_30;
    if (v < 0x7f) {
        obj->field_20 = 0x00808080u;
        obj->flags_2c |= 0x02;
    }
    return v;
}
