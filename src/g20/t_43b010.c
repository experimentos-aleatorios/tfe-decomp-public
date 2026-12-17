/*
 * probes/r_43b010/READABLE.c -- Clean C reconstruction of 0x0043b010 (47 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043b010..0x0043b040 (TU 20, GAME).
 * - Semantics: Sets two global short flags (0x00a371dc, 0x00a371da) to 1, clears
 *   two fields at offsets 0x2184/0x2188 in the __fastcall ECX object, and clears
 *   three global state dwords (0x004c6498, 0x004c649c, 0x004c64a0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B span, 47 B code, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern short g_00a371dc;
extern short g_00a371da;
extern int g_004c6498;
extern int g_004c649c;
extern int g_004c64a0;

typedef struct Obj43b010 {
    unsigned char pad[0x2184];
    int field_2184;
    int field_2188;
} Obj43b010;

void __fastcall t_43b010(Obj43b010 *obj)
{
    g_00a371dc = 1;
    g_00a371da = 1;
    obj->field_2184 = 0;
    obj->field_2188 = 0;
    g_004c6498 = 0;
    g_004c649c = 0;
    g_004c64a0 = 0;
}