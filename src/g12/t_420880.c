/*
 * probes/r_420880/cand.c -- Clean C reconstruction of 0x00420880 (77 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00420880..0x004208cd (TU 12, 77 B code / 80 B span).
 * - Signature: __fastcall, ecx=this, edx=table(short*), stack arg word at +0x0c.
 * - Behavior: if (this->flags_2e8 & 0x10) clear bits 0xB0, call fn_420630, return;
 *   else clear bits 0xA0, idx = fn_4201e0((short)arg), fn_420750(this, table[idx]).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int __fastcall fn_4201e0(int a);
extern void __fastcall fn_420630(void *this);
extern void __fastcall fn_420750(void *this, short val);

typedef struct Obj420880 {
    unsigned char pad0[0x2e8];
    unsigned short flags_2e8;
} Obj420880;

void __fastcall t_420880(Obj420880 *this, short *table, short arg)
{
    unsigned short flags;

    flags = this->flags_2e8;
    if (flags & 0x10) {
        this->flags_2e8 = flags & 0xff4f;
        fn_420630(this);
        return;
    }

    this->flags_2e8 = flags & 0xff5f;
    fn_420750(this, table[fn_4201e0(arg)]);
}
