/*
 * probes/r_42d650/cand.c -- Clean C reconstruction of 0x0042d650 (38 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d650..0x0042d676 (TU 14, GAME).
 * - Semantics: Calls fn_42d150 on the container, then iterates count elements
 *   (stride 0x1c) from the container's first field; for each element whose
 *   first dword is non-zero, calls fn_42d150 on it.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_42d150(void *p);

typedef struct Item42d650 {
    int field0;
    char pad[0x18];
} Item42d650; /* sizeof == 0x1c */

typedef struct Container42d650 {
    Item42d650 *items;
} Container42d650;

void __fastcall t_42d650(Container42d650 *c, int count)
{
    int i;
    Item42d650 *p;

    fn_42d150(c);
    p = c->items;
    if (count > 0) {
        for (i = count; i != 0; i--) {
            if (p->field0 != 0)
                fn_42d150(p);
            p++;
        }
    }
}
