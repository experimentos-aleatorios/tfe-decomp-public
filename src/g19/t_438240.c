/*
 * probes/r_438240/READABLE.c -- Clean C reconstruction of 0x00438240 (97 B + 15 B align = 112 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00438240..0x004382b0 (TU 19, GAME).
 * - __fastcall, ecx = object pointer (self).
 * - Semantics: one-shot init guarded by flag 0x01000000 at +0x24C. If clear,
 *   calls fn_409ca0(self, 1), clears word at +0x2C2, sets the flag, copies a
 *   byte from lookup table g_00a362e2 indexed by ((unsigned)self->byte2F2 << 4)
 *   into +0x2FA, then calls fn_42e740((int)g_00a37c90, 0x2666, 2, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj438240 {
    unsigned char pad0[0x24C];
    unsigned int flags24C;
    unsigned char pad250[0x2C2 - 0x250];
    unsigned short word2C2;
    unsigned char pad2C4[0x2F2 - 0x2C4];
    unsigned char byte2F2;
    unsigned char pad2F3[0x2FA - 0x2F3];
    unsigned char byte2FA;
} Obj438240;

extern void __fastcall fn_409ca0(Obj438240 *self, int arg);
extern void __fastcall fn_42e740(int a, int b, int c, int d);

extern unsigned char g_00a362e2[];
extern short g_00a37c90;

void __fastcall t_438240(Obj438240 *self)
{
    if ((self->flags24C & 0x01000000) == 0) {
        fn_409ca0(self, 1);
        self->word2C2 = 0;
        self->flags24C |= 0x01000000;
        self->byte2FA = g_00a362e2[(unsigned int)self->byte2F2 << 4];
        fn_42e740((int)g_00a37c90, 0x2666, 2, 0);
    }
}
