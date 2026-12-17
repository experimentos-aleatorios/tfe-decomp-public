/*
 * probes/r_423870/READABLE.c -- Clean C reconstruction of 0x00423870 (83 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00423870..0x004238cf (TU 12). Fastcall ABI: the first and
 *   third arguments are unused; EDX holds the destination struct pointer and the
 *   value is the first stack argument.
 * - Semantics: Looks up g_00a30b5c[value >> 16]; if non-null, fills the primitive
 *   at p: pointer field, zeroed 0x0c field, code 0x13, low-byte width/height,
 *   tail fields 0x3c = 0x8d, 0x3e = 0x2f, 0x40 = 1, and 0x38 = 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS, differing=0; lawcheck --strict-code CLEAN;
 *   verify.py --plant PLANT OK.
 */

typedef struct S423870 {
    unsigned short code;
    unsigned char pad02[2];
    unsigned short w04;
    unsigned short w06;
    void *ptr08;
    unsigned int dw0c;
    unsigned char pad10[0x28];
    unsigned short w38;
    unsigned short pad3a;
    unsigned short w3c;
    unsigned short w3e;
    unsigned int dw40;
} S423870;

extern void *g_00a30b5c[];

void __fastcall t_423870(int unused1, S423870 *p, int unused2, int value)
{
    int lo = value & 0xff;
    int hi = (value >> 8) & 0xff;
    int idx = value >> 16;
    void *q = g_00a30b5c[idx];

    if (q != 0) {
        p->ptr08 = q;
        p->dw0c = 0;
        p->code = 0x13;
        p->w04 = (unsigned short)lo;
        p->w06 = (unsigned short)hi;
        p->w3c = 0x8d;
        p->w3e = 0x2f;
        p->dw40 = 1;
        p->w38 = 0;
    }
}
