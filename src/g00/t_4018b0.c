/*
 * src/g00/t_4018b0.c -- Clean C reconstruction of 0x004018b0 (88 B + 8 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004018b0..0x00401910 (TU 0, GAME).
 * - Semantics: State machine on an object: if flagA is set, resets it (and returns 0)
 *   when counter reaches 0x1e, else increments counter and returns 0; if flagA clear and
 *   flagB set, returns 1 when counter is 0 (clearing flagB), else decrements counter;
 *   otherwise returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 88/88 B code, 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    unsigned char pad0[0x90];
    short counter;
    unsigned char pad1[2];
    unsigned char flagA;
    unsigned char flagB;
} Obj;

int __fastcall t_4018b0(Obj *p)
{
    if (p->flagA) {
        if (p->counter == 0x1e) {
            p->flagA = 0;
            return 0;
        }
        p->counter++;
        return 0;
    }
    if (p->flagB) {
        if (p->counter == 0) {
            p->flagB = 0;
            return 1;
        }
        p->counter--;
    }
    return 0;
}
