/*
 * probes/r_445d40/READABLE.c -- Clean C reconstruction of 0x00445d40 (105 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00445d40 (TU 24, GAME).
 * - Semantics: Initializes four embedded arrays in a container object (this in
 *   ecx) by calling per-element init functions:
 *   0x280 entries of stride 0x20 at +0x21b0 via fn_457120,
 *   1 entry of stride 0x14 at +0x71d0 via fn_4570a0,
 *   0x310 entries of stride 0x28 at +0x71f8 via fn_457100,
 *   4 entries of stride 0x18 at +0xeca0 via fn_4570c0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct S20 {
    unsigned char pad[0x20];
} S20;

typedef struct S14 {
    unsigned char pad[0x14];
} S14;

typedef struct S28 {
    unsigned char pad[0x28];
} S28;

typedef struct S18 {
    unsigned char pad[0x18];
} S18;

typedef struct Obj445d40 {
    unsigned char pad0[0x21b0];
    S20 a[0x280];
    unsigned char pad71b0[0x71d0 - 0x21b0 - 0x280 * 0x20];
    S14 b[1];
    unsigned char pad71e4[0x71f8 - 0x71d0 - 1 * 0x14];
    S28 c[0x310];
    unsigned char padec78[0xeca0 - 0x71f8 - 0x310 * 0x28];
    S18 d[4];
} Obj445d40;

extern void __fastcall fn_457120(S20 *p);
extern void __fastcall fn_4570a0(S14 *p);
extern void __fastcall fn_457100(S28 *p);
extern void __fastcall fn_4570c0(S18 *p);

void __fastcall t_445d40(Obj445d40 *self)
{
    int i;
    S20 *p20;
    S14 *p14;
    S28 *p28;
    S18 *p18;

    p20 = self->a;
    for (i = 0x280; i != 0; i--) {
        fn_457120(p20);
        p20++;
    }

    p14 = self->b;
    for (i = 1; i != 0; i--) {
        fn_4570a0(p14);
        p14++;
    }

    p28 = self->c;
    for (i = 0x310; i != 0; i--) {
        fn_457100(p28);
        p28++;
    }

    p18 = self->d;
    for (i = 4; i != 0; i--) {
        fn_4570c0(p18);
        p18++;
    }
}
