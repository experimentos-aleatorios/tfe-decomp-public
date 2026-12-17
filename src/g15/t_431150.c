/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00431150 (124 bytes, TU 15).
 * Semantics: __fastcall method on Obj. If flag bit 0 of f248 is set, calls
 * fn_4322a0(o, ediVal, 8); otherwise stores ediVal to f18. Updates fields:
 * f2d2=p1, f248 |= 0x200, f10=ediVal, f2d4=p2. If f2f2 is not 2 or 3 and
 * f30a is set, sets bit 0x2 in short array at o+0xee indexed by
 * o->f20->inner->b46.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/Gr /O2), wibo 1.2.0.
 * Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 * verify.py --plant PLANT OK.
 */

typedef struct Inner {
    unsigned char pad[0x46];
    unsigned char b46;
} Inner;

typedef struct Mid {
    int pad0;
    Inner *inner;
} Mid;

typedef struct Obj {
    unsigned char pad0[0x10];
    int f10;
    unsigned char pad1[0x4];
    int f18;
    unsigned char pad2[0x4];
    Mid *f20;
    unsigned char pad3[0xee - 0x24];
    short arr[1];
    unsigned char pad4[0x248 - (0xee + 2)];
    int f248;
    unsigned char pad5[0x2d2 - 0x24c];
    short f2d2;
    short f2d4;
    unsigned char pad6[0x2f2 - 0x2d6];
    unsigned char f2f2;
    unsigned char pad7[0x30a - 0x2f3];
    unsigned char f30a;
} Obj;

extern void __fastcall fn_4322a0(Obj *o, int ediVal, int arg2);

void __fastcall t_431150(Obj *o, int ediVal, short p1, short p2)
{
    int flags;
    unsigned char al;

    if (o->f248 & 1) {
        fn_4322a0(o, ediVal, 8);
    } else {
        o->f18 = ediVal;
    }

    o->f2d2 = p1;
    flags = o->f248;
    al = o->f2f2;
    flags |= 0x200;
    o->f10 = ediVal;
    o->f248 = flags;
    o->f2d4 = p2;

    if (al != 2 && al != 3) {
        if (o->f30a) {
            unsigned int idx;
            short *p;
            idx = o->f20->inner->b46;
            p = &o->arr[idx];
            *p |= 2;
        }
    }
}
