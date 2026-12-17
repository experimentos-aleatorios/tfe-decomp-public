/*
 * probes/r_413a40/READABLE.c -- Clean C reconstruction of 0x00413a40..0x00413ab0 (106 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00413a40..0x00413ab0 (106 B code / 112 B span, merged census rows
 *   0x00413a40 [64 B] + 0x00413a80 [48 B], TU 10, GAME).
 * - Semantics: When g_004c6560 is non-null, clamps g_004c6560->hp_2c2 and g_00a68fcc to >= 0,
 *   computes clamped deficits against g_00a362d4[type_2f2].max_hp, and calls
 *   fn_4130d0(d1, d2, 0x80, 0x8000).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B merged span (106 B code), 0 differing bytes, 5/5 relocs exact,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Actor413a40 {
    unsigned char pad_00[0x2c2];
    short hp_2c2;
    unsigned char pad_2c4[0x2e];
    unsigned char type_2f2;
} Actor413a40;

typedef struct StatEntry413a40 {
    short max_hp;
    unsigned char pad_02[0x0e];
} StatEntry413a40;

extern Actor413a40 *g_004c6560;
extern StatEntry413a40 g_00a362d4[];
extern short g_00a68fcc;

extern void __fastcall fn_4130d0(int d1, int d2, int a3, int a4);

void __fastcall t_413a40(void)
{
    Actor413a40 *p = g_004c6560;

    if (p != 0) {
        int max_hp = g_00a362d4[p->type_2f2].max_hp;
        int d1, d2;

        if (p->hp_2c2 < 0) {
            p->hp_2c2 = 0;
        }
        d1 = max_hp - p->hp_2c2;
        if (d1 < 0) {
            d1 = 0;
        }
        if (g_00a68fcc < 0) {
            g_00a68fcc = 0;
        }
        d2 = max_hp - g_00a68fcc;
        if (d2 < 0) {
            d2 = 0;
        }
        fn_4130d0(d1, d2, 0x80, 0x8000);
    }
}
