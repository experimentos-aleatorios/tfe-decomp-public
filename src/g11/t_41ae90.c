/*
 * r_41ae90 -- angle/atan2-like lookup (quadrant + table)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ae90, 242 B code / 256 B span, GAME / TU 11.
 * - __fastcall convention: ECX = dx, EDX = dy; returns an angle/index in EAX.
 * - Zero arguments are clamped to 1 before any division.
 * - Uses lookup table g_004b2af8 (array of shorts) for the atan ratio.
 * - Quadrant is selected by the signs of dx/dy and their magnitude comparison,
 *   with each quadrant adding/subtracting a fixed 0x400-based offset.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 256/256 B built, 0 differing bytes vs. 242 B target code,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef short s16;

extern const s16 g_004b2af8[];

int __fastcall t_41ae90(int dx, int dy)
{
    if (dy == 0) {
        dy = 1;
    }
    if (dx == 0) {
        dx = 1;
    }

    if (dy >= 0) {
        if (dx >= 0) {
            if (dy >= dx) {
                return (int)g_004b2af8[(dx << 10) / dy];
            }
            return 0x400 - (int)g_004b2af8[(dy << 10) / dx];
        } else {
            dx = -dx;
            if (dy >= dx) {
                return 0x1000 - (int)g_004b2af8[(dx << 10) / dy];
            }
            return 0xC00 + (int)g_004b2af8[(dy << 10) / dx];
        }
    } else {
        dy = -dy;
        if (dx > 0) {
            if (dy >= dx) {
                return 0x800 - (int)g_004b2af8[(dx << 10) / dy];
            }
            return 0x400 + (int)g_004b2af8[(dy << 10) / dx];
        } else {
            dx = -dx;
            if (dy >= dx) {
                return 0x800 + (int)g_004b2af8[(dx << 10) / dy];
            }
            return 0xC00 - (int)g_004b2af8[(dy << 10) / dx];
        }
    }
}
