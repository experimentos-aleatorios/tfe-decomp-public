/* PORT NOTES */
typedef struct VoiceArg { unsigned int mask; unsigned int flags; short field_08; short field_0a; unsigned char pad_0c[0x08]; short field_14; short field_16; unsigned char pad_18[4]; void *ptr_1c; int field_20_pad; int field_24; int field_28; int field_2c; short field_30; short field_32; short field_34; short field_36; short field_38; short field_3a; unsigned char pad_3c[4]; } VoiceArg;
typedef struct { int f0; int f4; int f8; short fc; short fe; int f10; int f14; } Obj;
extern int g_00a6a720[24];
extern int __fastcall fn_406620(void);
extern void __fastcall fn_457f30(VoiceArg *arg);
extern void __fastcall fn_458150(int enable, unsigned int mask);
void __fastcall t_406450(Obj *self)
{
    VoiceArg va;
    int slot;
    if (self == 0) return;
    slot = fn_406620();
    va.flags = 0x1ff93;
    va.field_08 = self->fc;
    va.mask = 1u << slot;
    if (self->f14 < 0) va.field_08 = (short)(-(va.field_08 / self->f14));
    va.field_0a = self->fc;
    if (self->f14 > 0) va.field_0a = (short)(va.field_0a / self->f14);
    {
        int f8 = self->f8;
        int f10 = self->f10;
        va.ptr_1c = (void *)f8;
        va.field_20_pad = f8;
        va.field_30 = 0;
        va.field_24 = 1;
        va.field_28 = 1;
        va.field_32 = 0;
        va.field_34 = 0;
        va.field_36 = 0;
        va.field_38 = 0;
        va.field_2c = 3;
        va.field_14 = (short)((f10 << 12) / 44100);
    }
    fn_458150(0, 1u << slot);
    fn_457f30(&va);
    g_00a6a720[slot] = (int)self;
    fn_458150(1, 1u << slot);
}
