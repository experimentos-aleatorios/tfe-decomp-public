/*
 * src/g15/t_430720.c -- Clean C reconstruction of 0x00430720 (112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00430720..0x00430790 (TU 15, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct S {
    unsigned char pad[0x2f2];
    unsigned char v;
} S;

unsigned char __fastcall t_430720(S *p)
{
    unsigned char x = p->v;
    switch (x) {
        case 5: case 6: case 7: case 8:
        case 14:
        case 17:
        case 19: case 20:
        case 22:
        case 33:
        case 38:
            return 1;
        default:
            return 0;
    }
}
