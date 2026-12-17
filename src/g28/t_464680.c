/*
 * probes/r_464680/READABLE.c -- Clean C reconstruction of 0x00464680 (120 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464680..0x00464700 (TU 28, GAME).
 * - Semantics: Looks up a 5-int key (ecx, edx, key2, key3, key4) in a 16-entry
 *   table at 0x004b7590 (stride 0x28). Returns the entry's result dword on
 *   match, 0 on miss. If flags bit 3 is set returns 1; if bit 5 is set returns 2.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct LookupEntry {
    int result;
    int key0;
    int key1;
    int key2;
    int key3;
    int key4;
    int pad[4];
} LookupEntry; /* sizeof == 0x28 */

extern LookupEntry g_004b7590[16];

int __fastcall t_464680(int key0, int key1, int key2, int key3, int key4, unsigned char flags)
{
    int i;

    if (flags & 8)
        return 1;
    if (flags & 0x20)
        return 2;

    for (i = 0; i < 16; i++) {
        if (key0 == g_004b7590[i].key0 &&
            key1 == g_004b7590[i].key1 &&
            key2 == g_004b7590[i].key2 &&
            key3 == g_004b7590[i].key3 &&
            key4 == g_004b7590[i].key4) {
            return g_004b7590[i].result;
        }
    }
    return 0;
}
