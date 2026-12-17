/*
 * probes/r_458630/READABLE.c -- Clean C reconstruction of 0x00458630 (26 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458630..0x0045864a (TU 26, 26 B code + 6 B nop pad = 32 B span).
 * - Semantics: Copies three consecutive int fields from the object in ECX
 *   (offsets 0x14, 0x18, 0x1c) into globals g_00546c38, g_00546c3c, g_00546c40.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_00546c38;
extern int g_00546c3c;
extern int g_00546c40;

typedef struct T458630 {
    char pad0[0x14];
    int field14;
    int field18;
    int field1c;
} T458630;

void __fastcall t_458630(T458630 *p)
{
    g_00546c38 = p->field14;
    g_00546c3c = p->field18;
    g_00546c40 = p->field1c;
}
