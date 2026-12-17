/*
 * src/game/t_41f0d0.c -- Clean C reconstruction of 0x0041f0d0 (37 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041f0d0..0x0041f0ff (TU 12, GAME). Direct callers: 4.
 * - Semantics: __fastcall leaf returning int. Given an object pointer (ecx) and an
 *   integer code (edx), returns field at +0x98 for codes 0x1e/0x1c, field at +0x94
 *   for codes 0x1b/0x1d, and 0 otherwise.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct Obj {
    unsigned char pad0[0x94];
    int field94;
    int field98;
} Obj; /* sizeof >= 0x9c */

int __fastcall t_41f0d0(Obj *p, int code)
{
    if (code == 0x1e || code == 0x1c)
        return p->field98;
    if (code == 0x1b || code == 0x1d)
        return p->field94;
    return 0;
}
