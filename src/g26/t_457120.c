/*
 * probes/r_457120/READABLE.c -- Clean C reconstruction of 0x00457120 (19 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00457120..0x00457133 (TU 26, 19 B code, 32 B span with nops).
 * - Semantics: Initializes a PS1 GPU POLY_FT4-style header: sets code byte at +7 to 0x24,
 *   preserves the low 24 bits of the tag dword at +0, and sets its high byte to 0x07.
 * - Input: ecx = pointer to header object (__fastcall / thiscall-in-ecx convention).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (32/32 span, 0 differing), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct PolyHeader {
    unsigned int tag;
    unsigned char pad4[3];
    unsigned char code;
} PolyHeader;

void __fastcall t_457120(PolyHeader *p)
{
    unsigned int tag;

    tag = p->tag;
    p->code = 0x24;
    tag &= 0x00FFFFFFu;
    tag |= 0x07000000u;
    p->tag = tag;
}
