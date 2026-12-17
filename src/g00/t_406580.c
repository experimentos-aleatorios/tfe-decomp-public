/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406580..0x00406620 (151 B code / 160 B span)
 * - __fastcall(ecx=obj, edx=val), sub esp,0x44, FPO, callee-saved ebx/edi/esi/ebp.
 * - Clamp val to [0,0x3fff], store to obj->field_0c. Scan 24-slot table at
 *   g_00a6a720; for matching slots compute left/right volume shorts and call
 *   fn_457f30 with VoiceArg on stack.
 */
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

typedef struct Obj406580 {
    unsigned char pad_00[0x0c];
    int field_0c;
    unsigned char pad_10[4];
    int field_14;
} Obj406580;

extern int g_00a6a720[24];
extern void __fastcall fn_457f30(VoiceArg *arg);

void __fastcall t_406580(Obj406580 *obj, int val)
{
    int *p;
    int i;

    if (obj == 0)
        return;

    if (val > 0x3fff)
        val = 0x3fff;
    if (val < 0)
        val = 0;

    obj->field_0c = val;

    i = 0;
    p = g_00a6a720;
    do {
        if (*p == (int)obj) {
            VoiceArg arg;
            int field14;
            int field0c;
            int left;
            int right;
            int mask;

            field14 = obj->field_14;
            field0c = obj->field_0c;
            left = field0c;
            if (field14 < 0) {
                left = -(left / field14);
            }
            right = obj->field_0c;
            if (field14 > 0) {
                right = right / field14;
            }

            mask = 1 << i;
            arg.mask = mask;
            arg.flags = 3;
            arg.field_08 = (short)left;
            arg.field_0a = (short)right;
            fn_457f30(&arg);
        }
        p++;
        i++;
    } while ((int)p < (int)(g_00a6a720 + 24));
}
