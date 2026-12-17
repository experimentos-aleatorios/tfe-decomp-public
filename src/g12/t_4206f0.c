/*
 * src/g00/t_4206f0.c -- Clean C reconstruction of 0x004206f0 (83 B + 13 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004206f0..0x00420750 (TU 12, GAME).
 * - Semantics: If node flags has bit 0x40000 set, delegates to fn_420630. Otherwise, if
 *   field_2e8 has bit 0x1000 (0x10 in high byte) set, returns. Else clears low bits of
 *   field_2e8 (mask 0xff40), clears bits 0/1/2/4 of field_294, zeroes field_309, sets
 *   field_305=1, writes back, then follows node->next and clears bit 0x0020 of its
 *   field_2e8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B (83 code + 13 align), 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Node {
    unsigned char pad0[0x18];
    struct Node *next;          /* 0x18 */
    unsigned char pad1[0x250 - 0x1c];
    unsigned int flags;         /* 0x250 */
    unsigned char pad2[0x294 - 0x254];
    unsigned int field_294;     /* 0x294 */
    unsigned char pad3[0x2e8 - 0x298];
    unsigned short field_2e8;   /* 0x2e8 */
    unsigned char pad4[0x305 - 0x2ea];
    unsigned char field_305;    /* 0x305 */
    unsigned char pad5[0x309 - 0x306];
    unsigned char field_309;    /* 0x309 */
} Node;

extern void __fastcall fn_420630(Node *p);

void __fastcall t_4206f0(Node *p)
{
    if (p->flags & 0x40000) {
        fn_420630(p);
        return;
    }
    {
        unsigned short ax = p->field_2e8;
        if (ax & 0x1000) return;
        {
            unsigned int edx = p->field_294;
            ax &= 0xff40;
            edx &= 0xffffffe7;
            p->field_309 = 0;
            p->field_305 = 1;
            p->field_294 = edx;
            p->field_2e8 = ax;
            p = p->next;
            p->field_2e8 &= 0xffdf;
        }
    }
}