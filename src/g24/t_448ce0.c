/*
 * src/g24/t_448ce0.c -- Clean C reconstruction of 0x00448ce0 (128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00448ce0..0x00448d60 (TU 24, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char g_004c64d0;
extern unsigned char g_004c64d1;
extern unsigned char g_004c64f2;
extern unsigned char g_004c64f3;
extern short g_004c6514;
extern short g_004c6518;

void __fastcall t_448ce0(void)
{
    g_004c6514 = 0;

    if (g_004c64d0 != 0xFF) {
        if ((g_004c64d1 & 0xF0) == 0x40) {
            g_004c6514 = 1;
        }
    }

    if (g_004c64f2 != 0xFF) {
        if ((g_004c64f3 & 0xF0) == 0x40) {
            g_004c6514 |= 2;
        }
    }

    if (g_004c6514 == 3 || g_004c6514 == 1) {
        g_004c6518 = 0;
    } else if (g_004c6514 == 2) {
        g_004c6518 = 1;
    }
}
