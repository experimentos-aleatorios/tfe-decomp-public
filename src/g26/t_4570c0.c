/*
 * probes/r_4570c0/READABLE.c -- Clean C reconstruction of 0x004570c0 (19 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004570c0 (TU 26, GAME).
 * - Semantics: Initializes a GPU primitive header in-place: sets the code byte
 *   at offset +7 to 0x28 and rewrites the tag dword at offset +0 so its high
 *   byte becomes 0x05 while preserving the lower 24 bits.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (built=32, target_code=19, target_span=32, differing=0),
 *   lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct Prim {
    unsigned int tag;
    unsigned char pad4[3];
    unsigned char code;
} Prim;

void __fastcall t_4570c0(Prim *p)
{
    p->code = 0x28;
    p->tag = (p->tag & 0x00FFFFFFu) | 0x05000000u;
}
