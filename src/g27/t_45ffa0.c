/*
 * cand.c -- Clean C reconstruction of 0x0045ffa0 (55 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ffa0..0x0045ffd7 (TU 27, GAME).
 * - Semantics: Iterates over an array of object pointers [0..g_005db3e8),
 *   calling virtual method at vtable slot +0x10 on each non-null entry,
 *   then resets the count to 0.
 * - Globals: g_005db3e8 = int count; g_005d9428 = array of object pointers.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj {
    void (**vtable)(void);
} Obj;

extern int g_005db3e8;
extern Obj *g_005d9428[];

void __fastcall t_45ffa0(void)
{
    int i;
    int count;

    count = g_005db3e8;
    i = 0;
    if (count > 0) {
        Obj **p = g_005d9428;
        do {
            Obj *obj = *p;
            if (obj != 0) {
                ((void (__fastcall *)(Obj *))obj->vtable[4])(obj);
            }
            count = g_005db3e8;
            i++;
            p++;
        } while (i < count);
    }
    g_005db3e8 = 0;
}
