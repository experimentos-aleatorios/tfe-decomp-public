/*
 * probes/r_454af0/READABLE.c -- Clean C reconstruction of 0x00454af0 (80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454af0..0x00454b40 (TU 26, GAME).
 * - Semantics: Iterates 5000 slots (stride 8, starting at container+8).
 *   For each non-null slot pointer, destroys it: if global object g_005ea754
 *   has mode==2 and g_005e8edc==1, dispatches through the object's function
 *   pointer at offset 0x134; otherwise calls fn_45ee00. Clears the slot and
 *   finally resets container count at +4 to 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, differing=0, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Slot {
    void *ptr;
    int unk4;
} Slot; /* sizeof == 8 */

typedef struct Container {
    char pad0[4];
    int count;
    Slot slots[5000];
} Container;

typedef struct Obj005ea754 {
    int mode;
    char pad4[0x130];
    void (__fastcall *fn134)(void *self);
} Obj005ea754;

extern Obj005ea754 *g_005ea754;
extern int g_005e8edc;
extern void __fastcall fn_45ee00(void *ptr);

void __fastcall t_454af0(Container *self)
{
    int i;
    Slot *s;

    s = &self->slots[0];
    for (i = 5000; i != 0; i--) {
        if (s->ptr != 0) {
            Obj005ea754 *obj = g_005ea754;
            if (obj->mode == 2 && g_005e8edc == 1) {
                obj->fn134(s->ptr);
            } else {
                fn_45ee00(s->ptr);
            }
            s->ptr = 0;
        }
        s++;
    }
    self->count = 0;
}
