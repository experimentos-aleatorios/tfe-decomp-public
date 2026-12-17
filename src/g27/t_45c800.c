/*
 * probes/r_45c800/READABLE.c -- Clean C reconstruction of 0x0045c800 (93 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c800..0x0045c860 (TU 27, GAME).
 * - Semantics: If self->field_30c is non-null, release it. For small allocations
 *   (field_320 <= 8) call fn_462e10(&field_310), else call fn_45ee00(field_31c);
 *   then decrement g_00a86728, free field_30c via fn_45ee00, clear it to NULL,
 *   and decrement g_00a86730.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj45c800 {
    char pad0[0x30c];
    void *field_30c;
    char field_310[0x0c]; /* 0x310..0x31b, passed by address */
    void *field_31c;
    unsigned int field_320;
} Obj45c800;

extern int g_00a86728;
extern int g_00a86730;

extern void __fastcall fn_45ee00(void *p);
extern void __fastcall fn_462e10(void *p);

void __fastcall t_45c800(Obj45c800 *self)
{
    if (self->field_30c == 0) {
        return;
    }

    if (self->field_320 <= 8) {
        fn_462e10(&self->field_310[0]);
    } else {
        fn_45ee00(self->field_31c);
    }

    g_00a86728--;
    fn_45ee00(self->field_30c);
    self->field_30c = 0;
    g_00a86730--;
}
