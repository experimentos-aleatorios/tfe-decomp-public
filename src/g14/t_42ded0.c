/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0042ded0..0x0042df0d (TU 14, GAME).
 * Semantics: Initializes cached string lengths for a 23-entry table at
 * 0x004b33d8. Each 16-byte entry has two string pointers (offsets 0, 8)
 * and two length bytes (offsets 12, 13). For each entry it computes
 * strlen of the first string and, if present, the second string; a NULL
 * second string gets length 0.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 * Verification: screen.py + lawcheck --strict-code + verify.py --plant.
 */

#include <string.h>

typedef struct StrPairEntry {
    const char *a;          /* +0  */
    int unk4;               /* +4  */
    const char *b;          /* +8  */
    unsigned char aLen;     /* +12 */
    unsigned char bLen;     /* +13 */
    unsigned char pad14[2]; /* +14 */
} StrPairEntry; /* sizeof == 16 */

extern StrPairEntry g_004b33d8[23];

void __fastcall t_42ded0(void)
{
    int i;
    for (i = 0; i < 23; i++) {
        g_004b33d8[i].aLen = (unsigned char)strlen(g_004b33d8[i].a);
        if (g_004b33d8[i].b) {
            g_004b33d8[i].bLen = (unsigned char)strlen(g_004b33d8[i].b);
        } else {
            g_004b33d8[i].bLen = 0;
        }
    }
}
