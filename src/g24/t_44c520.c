/*
 * probes/r_44c520/READABLE.c -- Clean C reconstruction of 0x0044c520
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044c520..0x0044c5e9 (201 B code / 208 B span)
 * - Semantics: Flags at +0x248 use bit 0x40 (pending) and bit 0x80 (done).
 *   Updates entity from linked sub-object at +0x14. If that pointer is NULL,
 *   clears both flag bits with mask 0x3F. If pending is set and sub->b2C
 *   bit 0 is set: clears that byte bit, calls
 *   fn_4357a0(sub), copies 6 shorts sub+0x0C/0E/10/14/16/18 to
 *   self+0x310/312/314/318/31A/31C, stores result as self+0x316,
 *   calls fn_44ade0(result) and fn_44cd50(self, sub). Then clears done.
 *   Finally: result = fn_44f870(self->s2D0>>4, p20->s44>>4, 1);
 *   p20->s44 = result << 4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Flags {
    unsigned int reserved0 : 6;
    unsigned int pending : 1;
    unsigned int done : 1;
    unsigned int reserved1 : 24;
} Flags;

typedef struct Sub14 {
    unsigned char pad0[0x0C];
    short s0C;
    short s0E;
    short s10;
    short s12;
    short s14;
    short s16;
    short s18;
    unsigned char pad1A[0x2C - 0x1A];
    unsigned char b2C;
} Sub14;

typedef struct Sub20 {
    unsigned char pad0[0x44];
    short s44;
} Sub20;

typedef struct Entity {
    unsigned char pad0[0x14];
    Sub14 *p14;
    unsigned char pad18[0x20 - 0x18];
    Sub20 *p20;
    unsigned char pad24[0x248 - 0x24];
    Flags flags248;
    unsigned char pad24C[0x2D0 - 0x24C];
    short s2D0;
    unsigned char pad2D2[0x310 - 0x2D2];
    short s310;
    short s312;
    short s314;
    short s316;
    short s318;
    short s31A;
    short s31C;
} Entity;

extern int __fastcall fn_4357a0(Sub14 *p);
extern void __fastcall fn_44ade0(int val);
extern void __fastcall fn_44cd50(Entity *self, Sub14 *sub);
extern int __fastcall fn_44f870(int a, int b, int c);

void __fastcall t_44c520(Entity *self)
{
    Sub14 *sub;

    sub = self->p14;
    if (sub == 0) {
        self->flags248.pending = 0;
        self->flags248.done = 0;
        return;
    }

    if (self->flags248.pending) {
        if (sub->b2C & 1) {
            int val;
            sub->b2C &= 0xFE;
            val = fn_4357a0(self->p14);
            {
                Sub14 *s3 = self->p14;
                self->s310 = s3->s0C;
                self->s312 = s3->s0E;
                self->s314 = s3->s10;
                self->s318 = s3->s14;
                self->s31A = s3->s16;
                self->s31C = s3->s18;
                self->s316 = (short)val;
                fn_44ade0(val);
            }
            fn_44cd50(self, self->p14);
        }
        self->flags248.done = 0;
    }

    {
        Sub20 *p20 = self->p20;
        int result;
        result = fn_44f870(self->s2D0 >> 4, p20->s44 >> 4, 1);
        self->p20->s44 = (short)(result << 4);
    }
}
