/*
 * src/g24/t_449d10.c -- Clean C reconstruction of 0x00449d10 (304 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00449d10..0x00449e40 (TU 24, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

/*
 * probes/r_449d10/cand.c -- Clean C reconstruction of 0x00449d10
 */
typedef struct Vec3 {
    int x;
    int y;
    int z;
    int w;
} Vec3;

typedef struct Entity {
    char pad0[0x20];
    void *field_20;
    char pad24[0xc8];
    int field_ec;
    char padf0[0x5e];
    unsigned char field_14e;
    char pad14f[0x99];
    int field_1e8;
    char pade1c[0x14];
    int field_200;
    int field_204;
    int field_208;
    char pad20c[0xc];
    short field_218;
    short pad21A;
    short field_21C;
    char pad21E[0x26];
    int field_244;
    unsigned int field_248;
    unsigned int field_24c;
    unsigned int field_250;
    char pad254[0x62];
    short field_2b6;
    char pad2b8[0x4];
    short field_2BC;
    char pad2BE[0x2e];
    unsigned char field_2EC;
    char pad2ED[0x4];
    unsigned char field_2F1;
    char pad2F2[0x12];
    unsigned char field_304;
    char pad305[0x2];
    unsigned char field_307;
} Entity;

extern int g_004c6524;
extern Entity *g_00a2d720[];

extern void __fastcall fn_40c380(Entity *ent, int a2, Vec3 *out);
extern void __fastcall fn_433780(Entity *ent, int a2, int a3);
extern void __fastcall fn_4341d0(Entity *ent);
extern void __fastcall fn_446e90(Entity *ent, void *a2, int a3);
extern void __fastcall fn_4471b0(Entity *ent, int a2, int a3);
extern void __fastcall fn_44a690(Entity *ent, int a2, short a3);
extern void __fastcall fn_44e920(Entity *ent, void *a2, void *a3, int a4);

extern char g_00a5c680[];

void __fastcall t_449d10(void)
{
    int count;
    int i;
    Vec3 v;

    count = g_004c6524;
    i = 0;
    if (count <= 0)
        return;

    do {
        Entity *ent;

        ent = g_00a2d720[i];
        if (ent->field_20 != 0) {
            if (!(ent->field_248 & 0x200000) && ent->field_1e8 != 0) {
                fn_40c380(ent, ent->field_1e8, &v);
                                {
                    int v2 = (int)ent->field_2b6 << 4;
                    v2 = v2 + v.y;
                    ent->field_204 = -v2;
                }
            }

            fn_44a690(ent, ent->field_200 >> 8, (short)(ent->field_208 >> 8));
            fn_44e920(ent, ent->field_20, g_00a5c680, 0);
            fn_433780(ent, 0x81, 0x5f00);

            if (ent->field_24c & 0x21000000)
                fn_4341d0(ent);

            ent->field_248 |= 0x40000;
            if (!(ent->field_24c & 0x10)) {
                fn_446e90(ent, ent->field_20, ent->field_244);

                if ((ent->field_250 & 0x2000000) && ent->field_ec != 0 && (ent->field_14e & 1)) {
                    fn_4471b0(ent, ent->field_ec, ent->field_244);
                }
            }
        }
        i++;
    } while (i < g_004c6524);

    (void)count;
}
