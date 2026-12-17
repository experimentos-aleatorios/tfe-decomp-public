/*
 * probes/r_45f6c0/READABLE.c -- Clean C reconstruction of 0x0045f6c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f6c0 (TU 27, 87 B code / 96 B span)
 * - Semantics: Releases a slot by index. Loads the object at self->slots[index],
 *   calls vtable[7] on its +0x18 subobject. On success, decrements self->field_40
 *   and scans a 4x4 int table at +0x44, clearing any entry equal to index to -1.
 *   On failure, logs "liberezone failed" via fn_45b2b0(0, g_004b6c18).
 * - Inputs: this (ecx) = This*, index (stack) = slot index.
 * - Globals/externs: g_004b6c18 ("liberezone failed"), fn_45b2b0 (error/log).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (96 B, 0 differing), verify.py --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

typedef struct Obj18 {
    int (**vtbl)(void);
} Obj18;

typedef struct Obj {
    char pad0[0x18];
    Obj18 *p18;           /* 0x18 */
} Obj;

typedef struct This {
    Obj *slots[16];       /* 0x00 */
    int field_40;         /* 0x40 */
    int table[4][4];      /* 0x44 */
} This;

extern const char g_004b6c18[];
extern void __cdecl fn_45b2b0(int code, const char *msg);

void __fastcall t_45f6c0(This *self, int edx_unused, int index)
{
    Obj *obj;
    int i;
    int j;
    int *p;

    (void)edx_unused;
    obj = self->slots[index];
    if (((int (__fastcall *)(Obj18 *))obj->p18->vtbl[7])(obj->p18)) {
        self->field_40--;
        p = &self->table[0][0];
        for (i = 4; i != 0; i--) {
            for (j = 4; j != 0; j--) {
                if (*p == index)
                    *p = -1;
                p++;
            }
        }
    } else {
        fn_45b2b0(0, g_004b6c18);
    }
}
