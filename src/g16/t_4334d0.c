/*
 * src/.../t_4334d0.c -- Clean C reconstruction of 0x004334d0 (61 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004334d0..0x00433510 (TU 16, 61 B code, 3 B align nop).
 * - Semantics: Packs two 8.8-fixed-point fields taken from *this plus one 16-bit
 *   global into an 8-byte stack record, then hands it to fn_40c780 along with the
 *   sign-extended global:
 *       rec.x        = -(*this->pos_x >> 8)   (arithmetic shift, then negate)
 *       rec.y        =  -param                (low 16 bits of the negated arg)
 *       rec.height   =   *this->pos_y >> 8    (arithmetic shift, no negate)
 *       rec.depth    =   0x5c                 (constant)
 *   The global g_00a37c76 is read once and passed as the second argument.
 * - Globals: g_00a37c76 (extern short, read-only here).
 * - Structs: Obj4334d0 = caller object (8.8 fixed-point fields at +0x0c / +0x14);
 *   Tmp4334d0 = 4 x short record passed by pointer to fn_40c780.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Obj4334d0 {
    unsigned char pad0[0x0c];
    int pos_x;           /* 8.8 fixed point, offset +0x0c */
    unsigned char pad10[0x04];
    int pos_y;           /* 8.8 fixed point, offset +0x14 */
} Obj4334d0;

typedef struct Tmp4334d0 {
    short x;
    short y;
    short height;
    short depth;
} Tmp4334d0;

extern short g_00a37c76;
extern void __fastcall fn_40c780(Tmp4334d0 *rec, int arg);

void __fastcall t_4334d0(Obj4334d0 *this, int param)
{
    Tmp4334d0 rec;

    rec.x      = (short)(-(this->pos_x >> 8));
    rec.y      = (short)(-param);
    rec.height = (short)(this->pos_y >> 8);
    rec.depth  = 0x5c;

    fn_40c780(&rec, g_00a37c76);
}