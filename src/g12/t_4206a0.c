/*
 * probes/r_4206a0/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004206a0 (TU 12, GAME).
 * - Semantics: If obj->sub->flag is nonzero, clears bits in field_2e8 (mask 0xff40),
 *   clears bits 3/4 of field_294, zeroes field_309/30a, sets field_305=0x16, then
 *   follows obj->next and clears bit 0x20 of its field_2e8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Sub {
    unsigned char pad[0x16];
    unsigned char flag;         /* 0x16 */
} Sub;

typedef struct Obj {
    unsigned char pad0[0x18];
    struct Obj *next;           /* 0x18 */
    unsigned char pad1[0x10];
    Sub *sub;                   /* 0x2c */
    unsigned char pad2[0x294 - 0x30];
    unsigned int field_294;     /* 0x294 */
    unsigned char pad3[0x2e8 - 0x298];
    unsigned short field_2e8;   /* 0x2e8 */
    unsigned char pad4[0x305 - 0x2ea];
    unsigned char field_305;    /* 0x305 */
    unsigned char pad5[0x309 - 0x306];
    unsigned char field_309;    /* 0x309 */
    unsigned char field_30a;    /* 0x30a */
} Obj;

void __fastcall t_4206a0(Obj *p)
{
    Sub *s = p->sub;
    if (s->flag != 0) {
        unsigned int v294;
        unsigned short v2e8;
        v294 = p->field_294;
        v2e8 = p->field_2e8;
        v2e8 &= 0xff40;
        v294 &= 0xffffffe7;
        p->field_309 = 0;
        p->field_30a = 0;
        p->field_305 = 0x16;
        p->field_294 = v294;
        p->field_2e8 = v2e8;
        p = p->next;
        p->field_2e8 &= 0xffdf;
    }
}
