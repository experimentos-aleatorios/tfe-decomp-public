/*
 * src/g00/t_40a900.c -- Clean C reconstruction of 0x0040a900 (26 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a900..0x0040a920 (TU 0, GAME).
 * - Semantics: If the byte pointed to by g_004b5c58 has bit 3 set, calls fn_44dc20 and
 *   stores its low 16 bits into g_004c64c0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned char *g_004b5c58;
extern int g_004c64c0;
extern int __fastcall fn_44dc20(void);

void __fastcall t_40a900(void)
{
    if (*g_004b5c58 & 0x08) {
        g_004c64c0 = fn_44dc20() & 0xffff;
    }
}
