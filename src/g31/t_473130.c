typedef struct Sub473130 { unsigned char pad[0x1C]; int field1C; } Sub473130;
typedef struct Obj473130 { Sub473130 *sub; unsigned char pad4[8]; unsigned char palette[0x300]; } Obj473130;

extern int g_007a0c10;
extern void __fastcall fn_4749a0(void);
extern void __fastcall fn_4720f0(Obj473130 *obj);

void __fastcall t_473130(Obj473130 *obj, unsigned char *src)
{
    unsigned char zero = 0;

    if (src == 0) {
        unsigned char *dst = obj->palette + 1;
        int i = 256;
        do {
            dst[-1] = zero;
            dst[0] = zero;
            dst[1] = zero;
            dst += 3;
            i--;
        } while (i != 0);
    } else {
        unsigned char *s = src + 2;
        int i = 256;
        do {
            unsigned char *dst = obj->palette + 1 + (256 - i) * 3;
            dst[-1] = s[-2];
            dst[0] = s[-1];
            dst[1] = s[0];
            s += 3;
            i--;
        } while (i != 0);
    }

    fn_4749a0();

    if (g_007a0c10 == 0 && obj->sub != 0 && obj->sub->field1C == 8) {
        g_007a0c10 = 1;
        fn_4720f0(obj);
        g_007a0c10 = 0;
    }
}
