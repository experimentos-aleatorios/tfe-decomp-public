/*
 * src/g00/t_4060a0.c -- Clean C reconstruction of 0x004060a0 (168 B code / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004060a0..0x00406150 (TU 0, GAME region).
 * - Semantics: Reads the `state` byte at offset 0x60 of the object pointed to by
 *   g_004b5c58. For states 2 and 3 it writes 0xFF; for states 1, 4, 0x40, 0x60
 *   it writes 0x80; all other states (including 0) leave the byte unchanged.
 *   The compiler builds a jump table indexed by (state - 1) with a range check
 *   of <= 0x5F, matching the original 7-entry table.
 * - Global: g_004b5c58 (Obj *), holding the current game object.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 *   __cdecl is used because the original function has no parameters and no
 *   fastcall register save; the emitted code matches the target byte-for-byte.
 * - Verification: 176/176 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj {
    unsigned char pad[0x60];
    unsigned char state;
} Obj;

extern Obj *g_004b5c58;

void __cdecl t_4060a0(void)
{
    Obj *p = g_004b5c58;
    switch (p->state) {
    case 2:
        p->state = 0xFF;
        return;
    case 3:
        p->state = 0xFF;
        return;
    case 1:
        p->state = 0x80;
        return;
    case 4:
        p->state = 0x80;
        return;
    case 0x40:
        p->state = 0x80;
        return;
    case 0x60:
        p->state = 0x80;
        return;
    default:
        break;
    }
}
