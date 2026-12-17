/*
 * probes/r_4243e0/READABLE.c -- Clean C reconstruction of 0x004243e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004243e0..0x004244ad (205 B code / 208 B span), TU 12.
 * - Calling convention: __fastcall, (src in ECX, dst in EDX, unused + id on stack).
 * - Semantics: Initializes Dest fields based on id.
 *   id == 0: copies 3 shorts from src; sets fixed UI/color params.
 *   id in [1..0x29]: looks up g_00a30b58[id]; if present, derives position
 *   from entry f200/f208 (negated / >>8) and f2b6 (negated); sets params.
 *   Common tail: stores di to f04/f3e, position to f14/f16/f18, f06=0, f00=0x29.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 208/208 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Src0 {
    short x;
    short y;
    short z;
} Src0;

typedef struct TableEntry {
    unsigned char pad0[0x200];
    int f200;
    unsigned char pad204[4];
    int f208;
    unsigned char pad20c[0xaa];
    short f2b6;
} TableEntry;

typedef struct Dest {
    short f00;
    unsigned char pad02[2];
    short f04;
    short f06;
    unsigned char pad08[0x0c];
    short f14;
    short f16;
    short f18;
    unsigned char pad1a[0x12];
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[6];
    short f38;
    short f3a;
    short f3c;
    short f3e;
    int f40;
} Dest;

extern TableEntry *g_00a30b58[];

void __fastcall t_4243e0(Src0 *src, Dest *dst, int unused, int id)
{
    short ax;
    short si;
    short cx;
    short di;
    TableEntry *e;

    (void)unused;

    if (id != 0) {
        if (id > 0x29) {
            return;
        }
        e = g_00a30b58[id];
        if (e == 0) {
            return;
        }
        ax = (short)(-e->f200 >> 8);
        si = (short)(-e->f2b6);
        cx = (short)(e->f208 >> 8);
        di = 100;
        dst->f2c = di;
        dst->f2e = di;
        dst->f30 = di;
        di = 8;
        dst->f40 = di;
        dst->f3c = 0x12;
        dst->f3a = 0x15;
        dst->f38 = 0x0a;
    } else {
        ax = src->x;
        si = src->y;
        cx = src->z;
        di = 0x5f;
        dst->f2c = di;
        dst->f2e = di;
        dst->f30 = 0x50;
        dst->f40 = 0x1b;
        dst->f3c = 0x38;
        dst->f3a = 0x0f;
        dst->f38 = 0x0d;
        di = 0x11;
    }

    dst->f04 = di;
    dst->f3e = di;
    dst->f14 = ax;
    dst->f16 = si;
    dst->f18 = cx;
    dst->f06 = 0;
    dst->f00 = 0x29;
}
