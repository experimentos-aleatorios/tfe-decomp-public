/*
 * t_478dd0.c -- Clean C reconstruction of 0x00478dd0 (53 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00478dd0..0x00478e04 (TU 31, GAME).
 * - Semantics: Register an object in a per-slot list if the slot is empty.
 *   Uses this->field_08 as index into a stride-28-byte table at 0x7af390.
 *   If table[idx].field_0 is zero, sets it to 1, appends this to a global
 *   pointer array at 0x5d9428 using counter at 0x5db3e8, then increments counter.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SlotEntry {
    int field_0;
    int pad[6];
} SlotEntry; /* sizeof == 0x1c (28) */

typedef struct Obj478dd0 {
    char pad0[8];
    int field_08;
} Obj478dd0;

extern SlotEntry g_007af390[];
extern Obj478dd0 *g_005d9428[];
extern int g_005db3e8;

void __fastcall t_478dd0(Obj478dd0 *this)
{
    int idx;
    SlotEntry *entry;

    idx = this->field_08;
    entry = &g_007af390[idx];
    if (entry->field_0 == 0) {
        entry->field_0 = 1;
        g_005d9428[g_005db3e8] = this;
        g_005db3e8++;
    }
}
