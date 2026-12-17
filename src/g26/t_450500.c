/*
 * probes/r_450500/READABLE.c -- Clean C reconstruction of 0x00450500 (49 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00450500..0x00450531 (TU 26, GAME region).
 * - Semantics: scans a 64-entry array of 0x48-byte records downward from the
 *   last entry (g_00a2d338[0] in this layout, VA 0x00a2d338) looking for one
 *   with a zero short at +2. If found, clears the dword at +0x10 of that entry
 *   and returns it. If none found, clears globals g_00a2c182 (word) and
 *   g_00a2c190 (dword) and returns &g_00a2c180.
 * - Globals: table base 0x00a2d338, stride 0x48, 64 entries scanned.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (64/49 code, 0 differing), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Rec450500 {
    unsigned char pad0[2];
    short field2;
    unsigned char pad4[12];
    int field10;
    unsigned char pad14[0x30];
} Rec450500;

extern Rec450500 g_00a2d338[];
extern unsigned char g_00a2c180[];
extern short g_00a2c182;
extern int g_00a2c190;

void *__fastcall t_450500(void)
{
    Rec450500 *p;
    int i;

    p = &g_00a2d338[0];
    i = 0x3f;
    while (i >= 0) {
        if (p->field2 == 0) {
            p->field10 = 0;
            return p;
        }
        i--;
        p = (Rec450500 *)((char *)p - 0x48);
    }

    g_00a2c182 = 0;
    g_00a2c190 = 0;
    return g_00a2c180;
}
