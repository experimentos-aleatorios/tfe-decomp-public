/*
 * probes/r_4260e0/cand.c -- Clean C reconstruction of 0x004260e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004260e0..0x00426170 (138 B code / 144 B span, TU 13, GAME).
 * - __fastcall: ecx = this. Animation tick on object.
 * - If field_40 == field_3c: reset field_40, advance field_38; if field_38 == 8 clear
 *   field_00 and return. Else compute tile coords from field_38, call fn_425830 for
 *   draw setup, then update pos/angle fields and call fn_425720.
 */
extern int   g_00a2d7ec;
extern short g_00a5c66a;

extern void __fastcall fn_425830(void *ecx, int edx, int a3, int a4, int a5, short a6);
extern void __fastcall fn_425720(void *ecx, int edx, int a3, int a4);

typedef struct Inner4260e0 {
    unsigned char pad00[0x38];
    void *target;
} Inner4260e0;

typedef struct Outer4260e0 {
    unsigned char pad00[4];
    Inner4260e0 *inner;
} Outer4260e0;

typedef struct Obj4260e0 {
    short field_00;
    short pad02;
    short field_04;
    short pad06;
    char  pad08[8];
    Outer4260e0 *field_10;
    char  pad14[8];
    short field_1c;
    short field_1e;
    short field_20;
    short pad22;
    char  pad24[0x14];
    short field_38;
    short pad3a;
    short field_3c;
    short pad3e;
    int   field_40;
    int   field_44;
} Obj4260e0;

void __fastcall t_4260e0(Obj4260e0 *this_)
{
    int row;
    int col;

    if (this_->field_40 == (int)this_->field_3c) {
        this_->field_40 = 0;
        if (++this_->field_38 == 8) {
            this_->field_00 = 0;
            return;
        }
    }

    row = (int)this_->field_38 & 0x3;
    col = ((int)this_->field_38 & 0xC) * 8 + 0x40;
    fn_425830(this_->field_10->inner->target,
              row << 5, col, 0x1F, 0x1F, this_->field_04);

    this_->field_40++;
    this_->field_1c = 0;
    this_->field_1e = (short)(0x400 - g_00a5c66a);
    this_->field_20 = 0xC00;
    fn_425720(this_, g_00a2d7ec, this_->field_44, 1);
}
