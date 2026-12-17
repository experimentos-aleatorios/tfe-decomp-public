/*
 * probes/r_464f40/cand.c -- Clean C reconstruction of 0x00464f40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464f40..0x00464fa0 (TU 28, 84 B code / 96 B span).
 * - Semantics: If this->f610, this->f614, and this->f6a8 are set and
 *   g_005f160c < 15, copies the 0x6e8-byte record into g_005ea768[g_005f160c]
 *   and increments g_005f160c. Always returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Rec {
    unsigned char pad0[0x610];
    int f610;
    int f614;
    unsigned char pad618[0x6a8 - 0x618];
    int f6a8;
    unsigned char pad6ac[0x6e8 - 0x6ac];
} Rec; /* sizeof == 0x6e8 */

extern int g_005f160c;
extern Rec g_005ea768[15];

int __fastcall t_464f40(Rec *self)
{
    int idx;

    if (self->f610 == 0)
        goto done;
    if (self->f614 == 0)
        goto done;
    idx = g_005f160c;
    if (idx >= 15)
        goto done;
    if (self->f6a8 == 0)
        goto done;

    g_005ea768[idx] = *self;
    g_005f160c = idx + 1;
done:
    return 1;
}
