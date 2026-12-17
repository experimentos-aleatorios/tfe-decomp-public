/*
 * probes/r_446af0/READABLE.c -- Clean C reconstruction of 0x00446af0 (61 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00446af0..0x00446b30 (TU 24, 61 B code).
 * - Semantics: Scale the first three bytes (RGB) of a color triplet by
 *   (256 - clamp(fade, 0, 256)) / 256, fading the color toward black.
 * - Inputs: ECX = pointer to three color bytes, EDX = fade amount.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   PLANT OK.
 */

void __fastcall t_446af0(unsigned char *color, int fade)
{
    int scale;

    if (fade > 256)
        fade = 256;
    scale = 256 - fade;

    color[0] = (unsigned char)((color[0] * scale) >> 8);
    color[1] = (unsigned char)((color[1] * scale) >> 8);
    color[2] = (unsigned char)((color[2] * scale) >> 8);
}
