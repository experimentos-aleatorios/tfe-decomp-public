/*
 * Probe r_410c40 -- PC.EXE 0x00410c40 (196 B code / 208 B span)
 *
 * PORT NOTES:
 * - __fastcall, ecx = entity/object pointer.
 * - Clears state flags/fields, conditionally clears a flag in an indexed byte
 *   array based on obj->field_20 chain, then returns 0 if certain flags are set
 *   or byte at 0x2ec is nonzero. Otherwise initializes bytes at 0x302-0x309 and
 *   adjusts 0x294, returns 1.
 */

typedef struct Sub46 {
    unsigned char pad[0x46];
    unsigned char field_46;
} Sub46;

typedef struct Sub20 {
    unsigned char pad0[4];
    Sub46 *field_4;
} Sub20;

typedef struct Entity {
    unsigned char pad0[0x0c];
    int field_0c;
    int field_10;
    unsigned char pad14[0x0c];
    Sub20 *field_20;
    unsigned char pad24[0xca];
    short field_ee[1]; /* flagged entries at 0xee, stride 2 */
    unsigned char pad_ef[0x158];
    unsigned int flags_248;
    unsigned char pad24c[0x48];
    unsigned int field_294;
    unsigned char pad298[0x28];
    short field_2c0;
    unsigned char pad2c2[0x10];
    short field_2d2;
    short field_2d4;
    unsigned char pad2d6[0x16];
    unsigned char field_2ec;
    unsigned char pad2ed[0x15];
    unsigned char field_302;
    unsigned char field_303;
    unsigned char field_304;
    unsigned char field_305;
    unsigned char field_306;
    unsigned char pad307[1];
    unsigned char field_308;
    unsigned char field_309;
} Entity;

int __fastcall t_410c40(Entity *self)
{
    Sub20 *p20;
    unsigned int idx;

    self->flags_248 &= ~0x300u;
    p20 = self->field_20;
    self->field_2d4 = 0;
    self->field_2d2 = 0;
    self->field_0c = 0;
    self->field_10 = 0;

    if (p20 != 0) {
        idx = p20->field_4->field_46;
        {
            short *p = &self->field_ee[idx];
            *p &= 0xfffd;
        }
    }

    if (self->flags_248 & 0x780000u) {
        return 0;
    }
    if (self->field_2ec != 0) {
        return 0;
    }

    self->field_306 = 0x7f;
    self->field_308 = 0x7f;
    self->field_303 = 0x7f;

    {
        unsigned char v = self->field_304;
        if (v == 0x38 || v == 0x39 || v == 0x22 || v == 0x23 || self->field_2c0 <= 0x32) {
            self->field_305 = 0x14;
        } else {
            self->field_305 = 0;
        }
    }

    self->field_309 = 0;
    self->field_294 &= ~8u;
    self->field_302 = 0;
    return 1;
}
