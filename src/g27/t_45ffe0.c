/*
 * probes/r_45ffe0/READABLE.c -- Clean C reconstruction of PC.EXE 0x0045ffe0
 *                            (4 B code + 12 B alignment padding = 16 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ffe0..0x0045ffe4 (TU 27, GAME region; leaf accessor,
 *   no direct callers in range, no IAT imports, no string references).
 * - Semantics: __fastcall receives the object pointer in ECX and returns the
 *   32-bit field at offset 0x18 in EAX (`mov eax, [ecx+18h] / ret`).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct GameObj {
    unsigned char pad00[0x18]; /* 0x00..0x17: untouched by this accessor */
    int field18;               /* 0x18: value fetched for the caller */
} GameObj;

int __fastcall t_45ffe0(GameObj *o)
{
    return o->field18;
}
