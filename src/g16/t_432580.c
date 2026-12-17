/*
 * probes/r_432580/READABLE.c -- Clean C reconstruction of 0x00432580 (68 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00432580..0x004325d0 (TU 16, 68 B code + 12 B align = 80 B).
 * - Semantics: __fastcall(this, arg). Calls fn_40a340(this); if it returns 0, increments
 *   the low byte of arg. Clears bytes at +0x305 and +0x306, stores adjusted byte at +0x309,
 *   sets +0x308 to 0x7f, clears bits 0x18 in the dword at +0x294, then tail-calls logically
 *   into fn_4323e0(this).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj432580 {
    unsigned char pad0[0x294];
    unsigned int f294;
    unsigned char pad298[0x305 - 0x298];
    unsigned char f305;
    unsigned char f306;
    unsigned char pad307;
    unsigned char f308;
    unsigned char f309;
} Obj432580;

extern int __fastcall fn_40a340(void *this_);
extern void __fastcall fn_4323e0(void *this_);

void __fastcall t_432580(Obj432580 *this_, unsigned int arg)
{
    unsigned char a = (unsigned char)arg;

    if (fn_40a340(this_) == 0) {
        a++;
    }

    this_->f305 = 0;
    this_->f306 = 0;
    this_->f309 = a;
    this_->f294 &= ~0x18u;
    this_->f308 = 0x7f;
    fn_4323e0(this_);
}
