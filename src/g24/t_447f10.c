/*
 * probes/r_447f10/READABLE.c -- Clean C reconstruction of 0x00447f10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00447f10 (232 B code / 240 B span), TU 24, GAME.
 * - Semantics: If object not disabled by flags2c bit 1, computes screen-space
 *   args from globals g_00a5c660/g_00a5c664 and calls fn_41ae90. Then marks
 *   owner/child nodes dirty (flags47 |= 1) and applies angle adjustments based
 *   on flags24 bits 1/9: increments field_16/field_18 by 0xbb8, or computes
 *   field_40/field_44 from g_00a5c66a. Propagates field_40 through child chain.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 240/240 B span, 232 B code, 0 differing bytes, PASS.
 */

typedef struct Child {
    char pad00[0x0c];
    struct Child *next;    /* +0x0c */
    char pad10[0x30];
    short field_40;        /* +0x40 */
    char pad42[2];
    short field_44;        /* +0x44 */
    char pad46[1];
    unsigned char flags47; /* +0x47 */
} Child;

typedef struct Owner {
    char pad00[4];
    Child *child;          /* +0x04 */
    char pad08[0x3c];
    short field_44;        /* +0x44 */
    char pad46[1];
    unsigned char flags47; /* +0x47 */
} Owner;

typedef struct Obj {
    char pad00[4];
    Owner *owner;         /* +0x04 */
    char pad08[4];
    short field_0c;       /* +0x0c */
    char pad0e[2];
    short field_10;       /* +0x10 */
    char pad12[4];
    short field_16;       /* +0x16 */
    short field_18;       /* +0x18 */
    char pad1a[0xa];
    unsigned int flags24; /* +0x24 */
    char pad28[4];
    unsigned int flags2c; /* +0x2c */
} Obj;

extern short g_00a5c660;
extern short g_00a5c664;
extern short g_00a5c66a;

extern void __fastcall fn_41ae90(int a, int b);

void __fastcall t_447f10(Obj *self)
{
    Child *c;
    int di;

    if (self->flags2c & 2)
        return;

    fn_41ae90((short)self->field_0c - (short)g_00a5c660,
              (short)self->field_10 + (short)g_00a5c664);

    c = self->owner->child;
    if (c != 0) {
        c->flags47 |= 1;
        if (self->flags24 & 2) {
            if (self->flags24 & 0x200) {
                self->field_18 += 0xbb8;
            } else {
                c->field_40 = (short)((short)((g_00a5c66a - 0x800) << 4) - self->field_18);
            }
        } else if (self->flags24 & 0x200) {
            self->field_16 += 0xbb8;
        }

        di = (short)c->field_40;
        c = c->next;
        if (c == 0)
            return;

        do {
            c->flags47 |= 1;
            if ((self->flags24 & 2) && !(self->flags24 & 0x200)) {
                c->field_40 = (short)di;
            }
            c = c->next;
        } while (c != 0);
    } else {
        self->owner->flags47 |= 1;
        if (self->flags24 & 2) {
            if (self->flags24 & 0x200) {
                self->field_18 += 0xbb8;
            } else {
                self->owner->field_44 = (short)((g_00a5c66a - 0x800) << 4);
            }
        } else {
            self->field_16 += 0xbb8;
        }
    }
}
