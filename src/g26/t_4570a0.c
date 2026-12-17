/*
 * probes/r_4570a0/READABLE.c -- Clean C reconstruction of 0x004570a0 (19 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004570a0..0x004570b3 (TU 26, 19 code bytes + NOP padding).
 * - Semantics: Initializes a GPU primitive header in-place. Reads the tag word, sets
 *   the primitive code byte to 0x20, masks the tag to its lower 24 bits, ORs in the
 *   length field 0x04 in the top byte (0x04000000), and writes the tag back.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 19 B code, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, verify --plant PLANT OK.
 */

typedef struct PrimHeader {
    unsigned int tag;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
} PrimHeader;

void __fastcall t_4570a0(PrimHeader *p)
{
    unsigned int tag;

    tag = p->tag;
    p->code = 0x20;
    tag &= 0x00FFFFFF;
    tag |= 0x04000000;
    p->tag = tag;
}
