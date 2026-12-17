/*
 * src/g00/t_496870.c -- Clean C reconstruction of 0x00496870 (15 B code / 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00496870, TU 101 (GAME region).
 * - Semantics: ECX holds a `this`-like object; load a nested object pointer
 *   from offset 0x04, read a 32-bit value at offset 0x2C of that nested
 *   object, and subtract the fourth (stack-passed) argument from it.
 *   MSVC fastcall: args 1-2 in ECX/EDX, args 3-4 on stack; callee cleans 8 B.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Inner496870 {
    unsigned char pad0[0x2C];
    int value;                  /* offset 0x2C */
} Inner496870; /* sizeof == 0x30 */

typedef struct Outer496870 {
    unsigned char pad0[0x04];
    Inner496870 *inner;         /* offset 0x04 */
} Outer496870; /* sizeof == 0x08 */

int __fastcall t_496870(Outer496870 *self, int unused_edx, int unused_stack, int arg)
{
    return self->inner->value - arg;
}
