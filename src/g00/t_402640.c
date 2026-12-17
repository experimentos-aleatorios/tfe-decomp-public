/*
 * src/g00/t_402640.c -- Clean C reconstruction of 0x00402640 (42 B code + 6 B align = 48 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00402640..0x00402670 (TU 0, GAME).
 * - Semantics: Calls fn_458380(), then tests global g_004c62d8 against 0xff and the high
 *   nibble of g_004c62d9 against 0x40; on both conditions returns the bitwise complement
 *   of g_004c62da masked to 16 bits, otherwise returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned char g_004c62d8;
extern unsigned char g_004c62d9;
extern unsigned short g_004c62da;
extern void __fastcall fn_458380(void);

int __fastcall t_402640(void)
{
    fn_458380();
    if (g_004c62d8 != 0xff) {
        if ((g_004c62d9 & 0xf0) == 0x40) {
            return ~g_004c62da & 0xffff;
        }
    }
    return 0;
}
