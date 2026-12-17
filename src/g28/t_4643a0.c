/*
 * probes/r_4643a0/READABLE.c -- Clean C reconstruction of 0x004643a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004643a0..0x004643d2 (50 B code / 64 B span, TU 28, GAME).
 * - Semantics: Reads current index at +0x3B8 from object in ECX; if in range
 *   [0, count@+0x3C8), stores it to *out, increments the index, and returns 1.
 *   Otherwise returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Obj4643a0 {
    char pad0[0x3b8];
    int cur;   /* +0x3b8 */
    char pad3bc[0x0c];
    int count; /* +0x3c8 */
} Obj4643a0;

int __fastcall t_4643a0(Obj4643a0 *self, void *unused_edx, int *out)
{
    int cur = self->cur;
    if (cur >= 0 && cur < self->count) {
        *out = cur;
        self->cur = self->cur + 1;
        return 1;
    }
    return 0;
}
