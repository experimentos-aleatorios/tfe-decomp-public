/*
 * probes/r_454bd0/READABLE.c -- Clean C reconstruction of 0x00454bd0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454bd0..0x00454bd5 (21 B code / 32 B span, TU 26).
 * - Semantics: Copies 5 dwords (20 bytes) from src into global buffer at
 *   0x004c6570 and returns src in EAX.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Blob20 {
    unsigned int d[5];
} Blob20;

extern Blob20 g_004c6570;

const Blob20 *__fastcall t_454bd0(const Blob20 *src)
{
    g_004c6570 = *src;
    return src;
}
