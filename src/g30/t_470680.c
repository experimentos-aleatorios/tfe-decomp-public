/*
 * probes/r_470680/cand.c -- Clean C reconstruction of 0x00470680 + 0x004707c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470680..0x004707d0 (331 B code / 336 B span, TU 30, GAME).
 * - Semantics:
 *   - t_470680: Initializes Direct3D renderer backend descriptor g_005e9dd0:
 *     sets type=2, copies "Direct3D" name, sets flags/capabilities, installs
 *     function pointer table used by the rendering abstraction.
 *   - t_4707c0: Calls fn_4707d0() and returns 1.
 * - Globals: descriptor at g_005e9dd0, string "Direct3D" at g_004b8ce0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 without /Gy) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 * - Verification: screen.py + lawcheck --strict-code + verify.py --plant.
 */

typedef void (__fastcall *FnVoid)(void);

typedef struct RendererDesc {
    int type;           /* +0x00  0x5e9dd0 */
    char name[0xE4];    /* +0x04  0x5e9dd4 .. 0x5e9eb7 */
    int field_E8;       /* +0xE8  0x5e9eb8 */
    int field_EC;       /* +0xEC  0x5e9ebc */
    int field_F0;       /* +0xF0  0x5e9ec0 */
    int field_F4;       /* +0xF4  0x5e9ec4 */
    FnVoid fn_F8;       /* +0xF8  0x5e9ec8 */
    FnVoid fn_FC;       /* +0xFC  0x5e9ecc */
    FnVoid fn_100;      /* +0x100 0x5e9ed0 */
    FnVoid fn_104;      /* +0x104 0x5e9ed4 */
    FnVoid fn_108;      /* +0x108 0x5e9ed8 */
    FnVoid fn_10C;      /* +0x10C 0x5e9edc */
    FnVoid fn_110;      /* +0x110 0x5e9ee0 */
    FnVoid fn_114;      /* +0x114 0x5e9ee4 */
    FnVoid fn_118;      /* +0x118 0x5e9ee8 */
    FnVoid fn_11C;      /* +0x11C 0x5e9eec */
    FnVoid fn_120;      /* +0x120 0x5e9ef0 */
    FnVoid fn_124;      /* +0x124 0x5e9ef4 */
    FnVoid fn_128;      /* +0x128 0x5e9ef8 */
    int field_12C;      /* +0x12C 0x5e9efc */
    FnVoid fn_130;      /* +0x130 0x5e9f00 */
    FnVoid fn_134;      /* +0x134 0x5e9f04 */
    FnVoid fn_138;      /* +0x138 0x5e9f08 */
    FnVoid fn_13C;      /* +0x13C 0x5e9f0c */
    FnVoid fn_140;      /* +0x140 0x5e9f10 */
    FnVoid fn_144;      /* +0x144 0x5e9f14 */
    FnVoid fn_148;      /* +0x148 0x5e9f18 */
    FnVoid fn_14C;      /* +0x14C 0x5e9f1c */
    FnVoid fn_150;      /* +0x150 0x5e9f20 */
    FnVoid fn_154;      /* +0x154 0x5e9f24 */
} RendererDesc;

extern RendererDesc g_005e9dd0;
extern const char g_004b8ce0[];

extern void __fastcall fn_463650(void);
extern void __fastcall fn_4637f0(void);
extern void __fastcall fn_463810(void);
extern void __fastcall fn_463a00(void);
extern void __fastcall fn_463a60(void);
extern void __fastcall fn_463ee0(void);
extern void __fastcall fn_463ea0(void);
extern void __fastcall fn_463f50(void);
extern void __fastcall fn_463fa0(void);
extern void __fastcall fn_470530(void);
extern void __fastcall fn_463f80(void);
extern void __fastcall fn_463fd0(void);
extern void __fastcall fn_464090(void);
extern void __fastcall fn_460220(void);
extern void __fastcall fn_478010(void);
extern void __fastcall fn_468780(void);
extern void __fastcall fn_466fc0(void);
extern void __fastcall fn_467f90(void);
extern void __fastcall fn_467360(void);
extern void __fastcall fn_4677a0(void);
extern void __fastcall fn_468870(void);
extern void __fastcall fn_468e20(void);
extern void __fastcall fn_469580(void);
extern int __fastcall fn_4707d0(void);

extern char * __cdecl strcpy(char *dst, const char *src);

void __fastcall t_470680(void)
{
    g_005e9dd0.type = 2;
    strcpy(g_005e9dd0.name, g_004b8ce0);

    g_005e9dd0.field_EC = 1;
    g_005e9dd0.field_E8 = 0;
    g_005e9dd0.field_F0 = 0;
    g_005e9dd0.field_F4 = 1;

    g_005e9dd0.fn_F8  = fn_463650;
    g_005e9dd0.fn_100 = fn_463ee0;
    g_005e9dd0.fn_104 = fn_463810;
    g_005e9dd0.fn_108 = fn_463ea0;
    g_005e9dd0.fn_10C = fn_463a00;
    g_005e9dd0.fn_110 = fn_463a60;
    g_005e9dd0.fn_114 = fn_463f50;
    g_005e9dd0.fn_118 = fn_463fa0;
    g_005e9dd0.fn_11C = fn_470530;
    g_005e9dd0.fn_120 = fn_463f80;
    g_005e9dd0.fn_124 = fn_463fd0;
    g_005e9dd0.fn_128 = fn_464090;
    g_005e9dd0.fn_FC  = fn_4637f0;
    g_005e9dd0.fn_130 = fn_460220;
    g_005e9dd0.fn_134 = fn_478010;
    g_005e9dd0.fn_138 = fn_468780;
    g_005e9dd0.fn_13C = fn_466fc0;
    g_005e9dd0.fn_140 = fn_467f90;
    g_005e9dd0.fn_144 = fn_467360;
    g_005e9dd0.fn_148 = fn_4677a0;
    g_005e9dd0.fn_14C = fn_468870;
    g_005e9dd0.fn_150 = fn_468e20;
    g_005e9dd0.fn_154 = fn_469580;
}

int __fastcall t_4707c0(void)
{
    fn_4707d0();
    return 1;
}
