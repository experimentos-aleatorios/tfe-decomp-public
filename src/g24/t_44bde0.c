/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044bde0..0x0044be40 (TU 24, 91 B code / 96 B span).
 * - Semantics: Clears flag 0x20 on self and removes it from g_00a36574.list[].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Obj44bc20 {
    unsigned char pad0[0x24c];
    unsigned int flags24c;
} Obj44bc20;

typedef struct ObjRegistry {
    int count;
    Obj44bc20 *list[10];
} ObjRegistry;

extern ObjRegistry g_00a36574;

void __fastcall t_44bde0(Obj44bc20 *self)
{
    unsigned int flags;
    int i;

    flags = self->flags24c;
    if (flags & 0x20) {
        int j;
        self->flags24c = flags & ~0x20;
        for (i = 0; i < g_00a36574.count; i++) {
            if (g_00a36574.list[i] == self) {
                j = i;
                goto found;
            }
        }
        return;
    found:
        g_00a36574.count = g_00a36574.count - 1;
        if (i < g_00a36574.count) {
            Obj44bc20 **q;
            q = &g_00a36574.list[i];
            do {
                *q = q[1];
                j++;
                q++;
            } while (j < g_00a36574.count);
        }
    }
}
