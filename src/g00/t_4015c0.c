/*
 * probes/r_4015c0/READABLE.c -- Clean C reconstruction of 0x004015c0 (82 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004015c0..0x00401620 (TU 0, GAME region).
 * - Semantics: Calls fn_458380 (0x00458380), then reads the PS1-style draw-mode state:
 *   g_004c6290 (byte) must not be 0xff, g_004c6291 (byte) must have its high nibble
 *   equal to 0x40, and the inverted 16-bit value at g_004c6292 supplies the active
 *   flag bits. Returns the subset of {0x80, 0x20, 0x10, 0x40} whose bits are set
 *   in the inversion; otherwise returns 0.
 * - Globals: extern unsigned char g_004c6290, g_004c6291; extern unsigned short g_004c6292.
 * - Callee: extern void __fastcall fn_458380(void).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */
extern void __fastcall fn_458380(void);
extern unsigned char g_004c6290;
extern unsigned char g_004c6291;
extern unsigned short g_004c6292;

int __fastcall t_4015c0(void)
{
    int result = 0;
    fn_458380();
    if (g_004c6290 != 0xff) {
        unsigned int bits = (unsigned int)(~g_004c6292) & 0xffffu;
        if ((g_004c6291 & 0xf0) == 0x40) {
            if (bits & 0x80) result = 0x80;
            if (bits & 0x20) result |= 0x20;
            if (bits & 0x10) result |= 0x10;
            if (bits & 0x40) result |= 0x40;
            return result;
        }
    }
    return 0;
}
