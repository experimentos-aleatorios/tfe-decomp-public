/*
 * probes/r_4325d0/READABLE.c -- Clean C reconstruction of 0x004325d0 (57 B + 7 B nop = 64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004325d0..0x00432610 (TU 16).
 * - Semantics: If bit 15 of flags at +0x294 is set, clears bits 3-4 of the
 *   flags low byte, resets fields at +0x305/+0x306, stores param at +0x309,
 *   sets +0x308 to 0x7F, writes flags back; if param != 0x33, tail-calls
 *   fn_4323e0.
 * - Caller convention: __fastcall (self in ECX, param in EDX).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Obj4325d0 {
    unsigned char pad0[0x294];
    unsigned int flags294;       /* +0x294 */
    unsigned char pad298[0x305 - 0x298];
    unsigned char field305;      /* +0x305 */
    unsigned char field306;      /* +0x306 */
    unsigned char pad307;
    unsigned char field308;      /* +0x308 */
    unsigned char field309;      /* +0x309 */
} Obj4325d0;

extern void __fastcall fn_4323e0(Obj4325d0 *self, int param);

void __fastcall t_4325d0(Obj4325d0 *self, int param)
{
    unsigned int flags = self->flags294;
    if (flags & 0x8000) {
        flags &= ~0x18u;
        self->field305 = 0;
        self->field306 = 0;
        self->field309 = (unsigned char)param;
        self->field308 = 0x7f;
        self->flags294 = flags;
        if (param != 0x33) {
            fn_4323e0(self, param);
        }
    }
}
