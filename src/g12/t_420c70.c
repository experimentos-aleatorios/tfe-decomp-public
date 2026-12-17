/*
 * src/game/t_420c70.c -- Clean C reconstruction of 0x00420c70 (124 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00420c70..0x00420cec (TU 12).
 * - Semantics: clears the display/list state of an object when its type has an
 *   enabled entry in the 16-byte-stride table at 0x00a362da, its sub-object has a
 *   nonzero flag, and its mode is not already 0x51.  Clears three byte fields,
 *   masks a flags word, sets mode 0x51, forces bit 7 of the draw attribute and
 *   clears bit 5 of the parent object's draw attribute.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: built=128 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Sub51 {
    unsigned char pad[0x51];
    unsigned char f_51;
} Sub51;

typedef struct Obj Obj;
struct Obj {
    unsigned char pad0[0x18];
    Obj *f_18;
    unsigned char pad1[0x2c - 0x18 - 4];
    Sub51 *f_2c;
    unsigned char pad2[0x294 - 0x2c - 4];
    unsigned int f_294;
    unsigned char pad3[0x2e8 - 0x294 - 4];
    unsigned short f_2e8;
    unsigned char pad4[0x2f2 - 0x2e8 - 2];
    unsigned char f_2f2;
    unsigned char pad5[0x305 - 0x2f2 - 1];
    unsigned char f_305;
    unsigned char f_306;
    unsigned char pad6;
    unsigned char f_308;
    unsigned char f_309;
    unsigned char f_30a;
};

extern unsigned char g_00a362da[];

void __fastcall t_420c70(Obj *self)
{
    unsigned int flags;
    unsigned short attr;

    if (g_00a362da[self->f_2f2 << 4] == 0)
        return;
    if (self->f_2c->f_51 == 0)
        return;
    if (self->f_309 == 0x51)
        return;

    self->f_305 = 0;
    self->f_306 = 0;
    self->f_30a = 0;

    flags = self->f_294;
    flags &= 0xffffffe7u;
    self->f_309 = 0x51;
    self->f_294 = flags;

    attr = self->f_2e8;
    attr &= 0xffc0;
    self->f_308 = 0x7f;
    attr |= 0x80;
    self->f_2e8 = attr;

    self->f_18->f_2e8 &= 0xffdf;
}
