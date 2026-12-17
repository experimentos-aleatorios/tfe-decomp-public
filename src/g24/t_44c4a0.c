/*
 * probes/r_44c4a0/cand.c -- Clean C reconstruction of 0x0044c4a0 (124 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044c4a0..0x0044c520 (TU 24, GAME).
 * - Semantics: If this->+0x14->+0x2c bit 0 is set, call fn_4357a0() on that
 *   subobject, clear bit 0, copy six 16-bit fields (+0x0c..+0x10, +0x14..+0x18)
 *   into this->+0x310..+0x31c, store fn_4357a0 result into this->+0x316, then
 *   call fn_44ade0(result) and fn_44cd50(this, this->+0x14).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Sub44 {
    unsigned char pad0[0x0c];
    short m0c;
    short m0e;
    short m10;
    unsigned char pad12[2];
    short m14;
    short m16;
    short m18;
    unsigned char pad1a[0x12];
    unsigned char flags2c;
    unsigned char pad2d[3];
} Sub44;

typedef struct Obj44 {
    unsigned char pad0[0x14];
    Sub44 *sub14;
    unsigned char pad18[0x2f8];
    short m310;
    short m312;
    short m314;
    short m316;
    short m318;
    short m31a;
    short m31c;
} Obj44;

extern int __fastcall fn_4357a0(Sub44 *self);
extern void __fastcall fn_44ade0(int v);
extern void __fastcall fn_44cd50(Obj44 *self, Sub44 *sub);

void __fastcall t_44c4a0(Obj44 *self)
{
    Sub44 *sub;
    int v;

    sub = self->sub14;
    if (sub->flags2c & 1) {
        v = fn_4357a0(sub);
        sub = self->sub14;
        sub->flags2c &= (unsigned char)~1;
        sub = self->sub14;
        self->m310 = sub->m0c;
        self->m312 = sub->m0e;
        self->m314 = sub->m10;
        self->m318 = sub->m14;
        self->m31a = sub->m16;
        self->m31c = sub->m18;
        self->m316 = (short)v;
        fn_44ade0(v);
        fn_44cd50(self, self->sub14);
    }
}