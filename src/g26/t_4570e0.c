/*
 * probes/r_4570e0/READABLE.c -- Clean C reconstruction of 0x004570e0 (19 B + 13 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004570e0..0x004570f3 (TU 26, GAME).
 * - Semantics: Initializes a GPU primitive header: sets code byte to 0x38 and
 *   patches the tag dword high byte to 0x08, preserving the lower 24 bits.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct GpuPrim {
    unsigned int tag;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
} GpuPrim;

void __fastcall t_4570e0(GpuPrim *p)
{
    p->code = 0x38;
    p->tag = (p->tag & 0x00FFFFFF) | 0x08000000;
}
