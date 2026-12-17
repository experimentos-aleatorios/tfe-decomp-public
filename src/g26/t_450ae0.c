extern short g_004c6558;

typedef struct Obj450ae0 {
    unsigned char pad[0x2f2];
    unsigned char field_2f2;
} Obj450ae0;

unsigned char __fastcall t_450ae0(Obj450ae0 *obj)
{
    unsigned char v;

    if (g_004c6558 == 0)
        return 0;

    v = obj->field_2f2;
    return !(v == 0x24 || v == 0x26 || v == 0x15 || v == 0x16 || v == 0x0e || v == 0x0b);
}
