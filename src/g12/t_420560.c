/*
 * src/game/t_420560.c -- Clean C reconstruction of 0x00420560 (72 B code / 80 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00420560..0x004205a8 (TU 12, GAME region).
 * - Semantics: Reads one byte at offset 0x309 of an Inner sub-object reached
 *   via the pointer at offset 0x18 of the fastcall 'this' argument (Outer).
 *   Returns 1 when the byte (read as a signed int) lies in any of these
 *   ranges: 0x2e..0x33, 0x3c..0x3f, 0x41..0x48, 0x4a..0x50, 0x52..0x53;
 *   returns 0 otherwise. The signed comparison is significant -- MSVC 5.0
 *   emits signed branch opcodes (jl/jle/jg) here, not unsigned ones.
 * - Inputs/outputs: Outer *o in ECX (__fastcall); int result in EAX.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B span, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Inner {
    unsigned char pad[0x309];
    unsigned char code;
} Inner;

typedef struct Outer {
    unsigned char pad[0x18];
    Inner *inner;
} Outer;

int __fastcall t_420560(Outer *o)
{
    int v = o->inner->code;

    return (v >= 0x2e && v <= 0x33) ||
           (v >= 0x3c && v <= 0x3f) ||
           (v >= 0x41 && v <= 0x48) ||
           (v >= 0x4a && v <= 0x50) ||
           (v >= 0x52 && v <= 0x53);
}
