#include <stdio.h>
/* PORT NOTES: matched target 0x0042e8f0 */
typedef struct VoiceArg {
    unsigned int mask;
    unsigned int flags;
    short field_08;
    short field_0a;
    unsigned char pad_0c[0x08];
    short field_14;
    short field_16;
    unsigned char pad_18[4];
    void *ptr_1c;
    int field_20_pad;
    int field_24;
    int field_28;
    int field_2c;
    short field_30;
    short field_32;
    short field_34;
    short field_36;
    short field_38;
    short field_3a;
    unsigned char pad_3c[4];
} VoiceArg;

typedef struct Obj42e8f0 {
    unsigned int flags;
    short pad04[3];
    short field0a;
    short pad0c[3];
    short field12;
} Obj42e8f0;

extern Obj42e8f0 *g_004b5c58;
extern unsigned int g_00a371e0;
extern void __fastcall fn_457f30(VoiceArg *arg);

void __fastcall t_42e8f0(unsigned char shift, short dx, short stackArg)
{
    Obj42e8f0 *obj;
    int base;
    int sx;
    int sy;
    VoiceArg cmd;
    int scale;

    obj = g_004b5c58;
    base = ((int)obj->field12 * (int)obj->field0a) / 128;
    sx = ((int)dx * base) / 128;
    sy = ((int)stackArg * base) / 128;
    if (obj->flags & 0x300000) {
        sx = (sx * (int)(((unsigned int)(unsigned short)g_00a371e0) >> 1)) / 15;
        sy = (sy * (int)(((unsigned int)(unsigned short)g_00a371e0) >> 1)) / 15;
    }
    cmd.flags = 3;
    cmd.field_08 = (short)sx;
    cmd.field_0a = (short)sy;
    cmd.mask = 1u << shift;
    fn_457f30(&cmd);
}
