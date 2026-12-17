/*
 * probes/r_42f7e0/READABLE.c -- Clean C reconstruction of 0x0042f7e0 (30 B code + 2 B align = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042f7e0..0x0042f800 (TU 14, GAME).
 * - Semantics: Reads a status byte at offset 0x305 of the object passed in ecx (fastcall).
 *   Returns 1 if that byte == 2, 2 if == 3, otherwise 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 30/30 B code, 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

typedef struct GameObject {
    unsigned char pad[0x305];
    unsigned char state; /* offset 0x305 */
} GameObject;

int __fastcall t_42f7e0(const GameObject *obj)
{
    unsigned char v = obj->state;
    if (v == 2) return 1;
    if (v == 3) return 2;
    return 0;
}
