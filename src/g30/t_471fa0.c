/*
 * probes/r_471fa0/READABLE.c -- Clean C reconstruction of 0x00471fa0 (92 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00471fa0 (TU 30, GAME).
 * - Semantics: Reads 256 system palette entries via GetSystemPaletteEntries,
 *   then copies RGB (shifted right by g_00a86704) into the 256x3 palette
 *   buffer at g_00a821c0, skipping the peFlags byte.
 * - Globals: g_00a8612c (HDC), g_00a86704 (shift count),
 *   g_00a821c0 (256*3-byte RGB destination).
 * - IAT: 0x004aa040 = GDI32.dll!GetSystemPaletteEntries (__declspec(dllimport)).
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct PaletteEntry {
    unsigned char peRed;
    unsigned char peGreen;
    unsigned char peBlue;
    unsigned char peFlags;
} PaletteEntry;

extern void *g_00a8612c;
extern unsigned char g_00a86704;
extern unsigned char g_00a821c0[256 * 3];

__declspec(dllimport) unsigned int __stdcall GetSystemPaletteEntries(void *hdc, unsigned int iStart,
    unsigned int cEntries, PaletteEntry *pPalEntries);

void __fastcall t_471fa0(void)
{
    PaletteEntry buf[256];
    unsigned char shift;
    int i;

    GetSystemPaletteEntries(g_00a8612c, 0, 256, buf);

    shift = g_00a86704;
    for (i = 0; i < 256; i++) {
        g_00a821c0[i * 3 + 0] = (unsigned char)(buf[i].peRed >> shift);
        g_00a821c0[i * 3 + 1] = (unsigned char)(buf[i].peGreen >> shift);
        g_00a821c0[i * 3 + 2] = (unsigned char)(buf[i].peBlue >> shift);
    }
}
