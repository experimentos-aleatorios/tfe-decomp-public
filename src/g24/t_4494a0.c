/*
 * probes/r_4494a0/cand.c -- Clean C reconstruction of 0x004494a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004494a0..0x00449574 (213 B code / 224 B span, TU 24, GAME)
 * - __fastcall, single object pointer in ecx.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj4494a0 {
    char pad0[0x200];
    int field_200;            /* 0x200 */
    char pad1[0x04];
    int field_208;            /* 0x208 */
    char pad2[0x0c];
    short field_218;          /* 0x218 */
    short field_21a;          /* 0x21a */
    short field_21c;          /* 0x21c */
    char pad3[0x02];
    short field_220;          /* 0x220 */
    short field_222;          /* 0x222 */
    short field_224;          /* 0x224 */
    char pad4[0x2a];
    int field_250;            /* 0x250 */
    char pad5[0x64];
    short field_2b8;          /* 0x2b8 */
    char pad6[0x30];
    unsigned char field_2ea;  /* 0x2ea */
    unsigned char field_2eb;  /* 0x2eb */
    char pad7[0x06];
    unsigned char field_2f2;  /* 0x2f2 */
    char pad8[0x0f];
    unsigned char field_302;  /* 0x302 */
    unsigned char field_303;  /* 0x303 */
    char pad9[0x01];
    unsigned char field_305;  /* 0x305 */
    unsigned char field_306;  /* 0x306 */
    char pad10[0x01];
    unsigned char field_308;  /* 0x308 */
    unsigned char field_309;  /* 0x309 */
} Obj4494a0;

extern short g_004ae9b4[];
extern short g_004c6558;
extern int g_004c6560;

extern void __fastcall fn_409ca0(Obj4494a0 *obj, int arg);
extern void __fastcall fn_410ff0(Obj4494a0 *obj, int arg);

void __fastcall t_4494a0(Obj4494a0 *s)
{
    int f208 = s->field_208;
    unsigned int u;

    s->field_2ea = (unsigned char)(s->field_200 >> 17);

    s->field_309 = 0;
    s->field_308 = 0;
    s->field_302 = 0;
    s->field_303 = 0;
    s->field_305 = 0;
    s->field_306 = 0;

    s->field_224 = 0;
    s->field_222 = 0;
    s->field_220 = 0;
    s->field_21c = 0;
    s->field_21a = 0;
    s->field_218 = 0;
    s->field_2b8 = 0;

    u = s->field_250;

    s->field_2eb = (unsigned char)(f208 >> 17);

    if (u & 0x20) {
        if (g_004c6558 == 3) {
            if (((unsigned char *)g_004c6560)[0x2f2] < 2) {
                if (s->field_2f2 == 0x13) {
                    if ((u & 3) == 0) {
                        fn_409ca0(s, 0);
                        goto after_call1;
                    }
                }
            }
        }
        fn_409ca0(s, g_004ae9b4[u & 3]);
        goto after_call1;
    }

    fn_409ca0(s, 0);

after_call1:
    u = (unsigned int)s->field_250;
    fn_410ff0(s, ((~u) >> 4) & 1);
}
