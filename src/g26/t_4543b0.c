/*
 * probes/r_4543b0/READABLE.c -- Clean C reconstruction of 0x004543b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004543b0..0x004543dd (45 B code / 48 B span, TU 26, GAME)
 * - Semantics: If obj->field60 is non-null and flags at g_00a5c7b4 have
 *   neither bit 0x40 nor 0x10 set, set bit 0x40, store 2 into
 *   g_00a5c7b8/g_00a5c7bc, and save obj to g_00a5c7ac.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: g_00a5c7b4 must be `unsigned short` (not `unsigned char`)
 *   to emit direct `test/or BYTE PTR [mem], imm8` instead of load-modify-store via AL.
 */

typedef struct Obj4543b0 {
    unsigned char pad0[0x60];
    void *field60;
} Obj4543b0;

extern unsigned short g_00a5c7b4;
extern int g_00a5c7b8;
extern int g_00a5c7bc;
extern Obj4543b0 *g_00a5c7ac;

void __fastcall t_4543b0(Obj4543b0 *obj)
{
    if (obj->field60 == 0)
        return;
    if (g_00a5c7b4 & 0x50)
        return;
    g_00a5c7b4 |= 0x40;
    g_00a5c7b8 = 2;
    g_00a5c7bc = 2;
    g_00a5c7ac = obj;
}
