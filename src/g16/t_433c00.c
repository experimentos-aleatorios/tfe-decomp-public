typedef struct Entity433c00 {
    unsigned char pad0[0x94];
    void *field_94;
    void *field_98;
    unsigned char pad9c[0x122 - 0x9c];
    short field_122;
    short field_124;
    unsigned char pad126[0x248 - 0x126];
    unsigned int flags_248;
} Entity433c00;

int __fastcall t_433c00(Entity433c00 *self)
{
    if (!(self->flags_248 & 0x4000u) &&
        self->field_94 && self->field_98 &&
        (self->field_122 & 0x1f00u) &&
        (self->field_124 & 0x1f00u))
        return 1;
    return 0;
}
