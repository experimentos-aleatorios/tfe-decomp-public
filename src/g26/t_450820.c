/*
 * PORT NOTES:
 * - Reconstructs PC.EXE VA 0x00450820..0x00450858 (56 bytes code, 64 bytes span)
 *   in TU26 (GAME).
 * - Function: __fastcall t_450820(t450820_obj *this_), ecx=this (MSVC /Gr).
 * - Semantics:
 *   - this->field_16 (u16 @+0x16) += 8
 *   - fn_424b60(&this->field_14, 2, this->field_44, 0)
 *   - fn_42e740((int)g_00A37C76, 0x2666, 2, 0)  ; g_00A37C76 is sign-extended (movswl)
 *   - this->field_2 (u16 @+0x02) = 0
 * - Externs: g_00A37C76 (s16 @0x00A37C76), fn_424b60 @0x00424b60,
 *   fn_42e740 @0x0042e740.
 * - Verification: screen.py PASS differing=0, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef unsigned short u16;
typedef short s16;

extern s16 g_00A37C76;

extern void __fastcall fn_424b60(void *a0, int a1, void *a2, int a3);
extern void __fastcall fn_42e740(int a0, int a1, int a2, int a3);

typedef struct {
    unsigned char _pad0[0x02];
    u16 field_2;               /* +0x02 */
    unsigned char _pad4[0x14 - 0x04];
    unsigned char field_14[1]; /* +0x14, base passed to fn_424b60 */
    u16 field_16;              /* +0x16 */
    unsigned char _pad18[0x44 - 0x18];
    void *field_44;            /* +0x44 */
} t450820_obj;

void __fastcall t_450820(t450820_obj *this_)
{
    this_->field_16 = (u16)(this_->field_16 + 8);

    fn_424b60((void *)&this_->field_14[0], 2, this_->field_44, 0);

    fn_42e740((int)g_00A37C76, 0x2666, 2, 0);

    this_->field_2 = 0;
}
