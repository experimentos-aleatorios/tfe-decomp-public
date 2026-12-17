/*
 * probes/r_497780/READABLE.c -- Clean C reconstruction of 0x00497780 (56 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497780..0x004977b8 (TU 101, GAME).
 * - Semantics: Allocates a 0x6C-byte object through this->alloc vtable slot 0
 *   (__fastcall, ecx=self, edx=1, stack size=0x6C), stores it at self+0x164,
 *   sets its vptr to g_004977c0, then zeroes four 4-dword arrays at object
 *   offsets +0x2C, +0x3C, +0x4C, +0x5C.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (64/64 B, 0 differing), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Obj4C {
    void *vptr;
    char pad04[0x28];
    int a[4]; /* +0x2C */
    int b[4]; /* +0x3C */
    int c[4]; /* +0x4C */
    int d[4]; /* +0x5C */
} Obj4C;

typedef struct This497780 {
    char pad00[4];
    void **alloc; /* vtable-like: call (*alloc)[0] */
    char pad08[0x15C];
    Obj4C *obj; /* +0x164 */
} This497780;

extern unsigned char g_004977c0[];

void __fastcall t_497780(This497780 *self)
{
    Obj4C *obj;
    int i;

    obj = (Obj4C *)((void *(__fastcall *)(void *, int, int))self->alloc[0])(self, 1, 0x6C);
    self->obj = obj;
    *(void **)obj = g_004977c0;

    for (i = 0; i < 4; i++) {
        obj->b[i] = 0;
        obj->a[i] = 0;
        obj->d[i] = 0;
        obj->c[i] = 0;
    }
}
