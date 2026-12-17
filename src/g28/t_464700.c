/*
 * probes/r_464700/READABLE.c -- Clean C reconstruction of 0x00464700
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464700..0x00464770 (108 B code / 112 B span, TU 28, GAME).
 * - Semantics: linear search of the 16-entry table at 0x004B7590 (stride 0x28).
 *   When the first DWORD of an entry equals the id (ECX) and the field index
 *   (EDX) is 0..3, returns that entry's DWORD field at +0x18..+0x24.
 *   Returns 0xFFFF if no entry matches.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Entry464700 {
    int id;
    char pad04[0x14];
    int fields[4];
} Entry464700; /* sizeof == 0x28 */

extern Entry464700 g_004b7590[16];

int __fastcall t_464700(int id, int field)
{
    int i = 0;
    Entry464700 *p = g_004b7590;

    while ((int)p < (int)&g_004b7590[16]) {
        if (p->id == id) {
            if ((unsigned int)field <= 3) {
                switch (field) {
                case 0: return g_004b7590[i].fields[0];
                case 1: return g_004b7590[i].fields[1];
                case 2: return g_004b7590[i].fields[2];
                case 3: return g_004b7590[i].fields[3];
                }
            }
        }
        p++;
        i++;
    }
    return 0xFFFF;
}
