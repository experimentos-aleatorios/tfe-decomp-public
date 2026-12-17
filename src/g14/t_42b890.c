/*
 * probes/r_42b890/cand.c -- Clean C reconstruction of PC.EXE 0x0042b890 (177 B code).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042b890 (TU 14, GAME).
 * - Semantics: Clears transient input state flags held in an object's flag word
 *   at +0x24c. Bit 0x80000000 -> walk the input table g_00a366ac (count
 *   g_00a366a8, stride 0x48) clearing entries whose type word is 9 or 10.
 *   Bit 0x400000 -> same walk clearing entries whose type word is 0x13/0x14/0x15.
 *   Both bits are cleared from the flag word afterwards.
 * - Globals: g_00a366a8 (int, entry count), g_00a366ac (InputEntry *).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct InputEntry {
    short type;
    char pad[0x46];
} InputEntry; /* sizeof == 0x48 */

typedef struct Obj42B890 {
    char pad[0x24c];
    unsigned int flags;
} Obj42B890;

extern int g_00a366a8;
extern InputEntry *g_00a366ac;

void __fastcall t_42b890(Obj42B890 *self)
{
    int count;
    int i;
    InputEntry *p;

    if (self->flags & 0x80000000u) {
        count = g_00a366a8;
        p = g_00a366ac;
        for (i = 0; i < count; i++, p++) {
            if (p->type == 9)
                p->type = 0;
            if (p->type == 10)
                p->type = 0;
            count = g_00a366a8;
        }
    }

    self->flags &= 0x7fffffffu;
    if (self->flags & 0x400000u) {
        count = g_00a366a8;
        p = g_00a366ac;
        for (i = 0; i < count; i++, p++) {
            if (p->type == 0x13)
                p->type = 0;
            if (p->type == 0x14)
                p->type = 0;
            if (p->type == 0x15)
                p->type = 0;
            count = g_00a366a8;
        }
    }

    self->flags &= ~0x400000u;
}
