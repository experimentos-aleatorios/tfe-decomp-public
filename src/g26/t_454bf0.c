/*
 * probes/r_454bf0/READABLE.c -- Clean C reconstruction of 0x00454bf0 (53 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454bf0 (TU 26, GAME), 12 direct callers, leaf.
 * - Semantics: Copies a 0x5C-byte (0x17 dwords) object from src into global g_004c68b8.
 *   If src->b18 is non-zero, calls g_005ea754->fn124(src->b19, src->b1a, src->b1b)
 *   via __fastcall at vtbl offset 0x124. Returns src.
 * - Globals: g_004c68b8 (destination object), g_005ea754 (object with vtbl-like fn at +0x124).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (0 differing), lawcheck --strict-code CLEAN, verify --plant OK.
 */

typedef struct Obj454BF0 {
    unsigned char data[0x18];
    unsigned char b18;
    unsigned char b19;
    unsigned char b1a;
    unsigned char b1b;
    unsigned char rest[0x40]; /* enough to cover 0x17 dwords = 0x5c bytes */
} Obj454BF0;

extern Obj454BF0 g_004c68b8;

typedef struct Obj5EA754 {
    unsigned char pad[0x124];
    void (__fastcall *fn124)(unsigned char b19, unsigned char b1a, unsigned char b1b);
} Obj5EA754;

extern Obj5EA754 *g_005ea754;

Obj454BF0 *__fastcall t_454bf0(Obj454BF0 *src)
{
    g_004c68b8 = *src;
    if (src->b18) {
        g_005ea754->fn124(src->b19, src->b1a, src->b1b);
    }
    return src;
}
