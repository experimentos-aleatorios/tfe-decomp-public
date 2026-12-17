/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425830 (t_425830), 74 bytes code / 80 bytes span.
 * - Signature: __fastcall, ret $0x10 (4 stack slots). ECX=self, DL=byte arg.
 *   Stack: [ret][u8@+4][u8@+8][u8@+C][u16@+10].
 * - Semantics: sets byte fields in *(*(self+0x18)) based on flag; two layouts
 *   swapped for (0x4/0x8) vs (0xC/0x10) pairs, then common tail for 0x5/0x9/0xD/0x11.
 * - Compiler: MSVC 5.0 SP3 /Gr /O2. Verified byte-identical.
 */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Obj {
    u8 pad[0x18];
    u8 *inner; /* +0x18 */
} Obj;

void __fastcall t_425830(Obj *self, u8 b, u8 a1, u8 a2, u8 a3, u16 flag)
{
    u8 *p = self->inner;
    u8 clv;

    if (flag != 0) {
        clv = a2;
        p[0x10] = b;
        clv = (u8)(clv + b);
        p[0x0C] = b;
        p[0x08] = clv;
        p[0x04] = clv;
    } else {
        clv = a2;
        p[0x08] = b;
        clv = (u8)(clv + b);
        p[0x04] = b;
        p[0x10] = clv;
        p[0x0C] = clv;
    }

    {
        u8 dlv = a1;
        u8 clv2 = a3;
        p[0x09] = dlv;
        clv2 = (u8)(clv2 + dlv);
        p[0x11] = dlv;
        p[0x0D] = clv2;
        p[0x05] = clv2;
    }
}
