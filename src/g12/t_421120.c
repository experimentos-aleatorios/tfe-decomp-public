/*
 * src/g12/t_421120.c -- Clean C reconstruction of 0x00421120 (64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00421120..0x00421160 (TU 12, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Node {
    char pad0[0x18];
    struct Node *next;          /* 0x18 */
    char pad1[0x294 - 0x1c];
    unsigned int field_294;     /* 0x294 */
    char pad2[0x2e8 - 0x298];
    unsigned short field_2e8;   /* 0x2e8 */
    char pad3[0x305 - 0x2ea];
    unsigned char field_305;    /* 0x305 */
    char pad4[0x309 - 0x306];
    unsigned char field_309;    /* 0x309 */
    unsigned char field_30a;    /* 0x30a */
} Node;

void __fastcall t_421120(Node *p)
{
    p->field_2e8 &= 0xff40;
    p->field_30a = 0;
    p->field_305 = 0;
    {
        unsigned int x = p->field_294;
        p->field_309 = 0x4a;
        x &= ~0x18;
        p->field_294 = x;
    }
    p = p->next;
    p->field_2e8 &= 0xffdf;
}
