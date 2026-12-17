/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d810..0x0044d830 (32 B, TU 25).
 * - Semantics: Clears most flag bits in the dword at *g_004b5c58, keeping
 *   only bits 0x02800000; clears g_004c6528; clears byte at offset 7 of
 *   *g_004b5c58.
 * - Globals: g_004b5c58 (pointer to struct with dword flags at +0, byte at +7),
 *   g_004c6528 (int).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Obj44d810 {
    unsigned int flags;
    unsigned char pad4[3];
    unsigned char field7;
} Obj44d810;

extern Obj44d810 *g_004b5c58;
extern int g_004c6528;

void __fastcall t_44d810(void)
{
    Obj44d810 *p = g_004b5c58;
    p->flags &= 0x02800000u;
    g_004c6528 = 0;
    g_004b5c58->field7 = 0;
}
