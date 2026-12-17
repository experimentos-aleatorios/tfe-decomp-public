/*
 * probes/r_45c4a0/READABLE.c -- Clean C reconstruction of 0x0045c4a0 (42 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c4a0..0x0045c4ca (TU 27, GAME).
 * - Semantics: Destructor-like cleanup for an object: releases the primary
 *   resource at offset 0 via fn_45d840, conditionally releases the secondary
 *   resource at offset 0x20 via fn_45ee00, decrements global g_00a86730, then
 *   finalizes the object itself via fn_45ee00.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (48/42 code, 0 differing), lawcheck --strict-code CLEAN, plant OK.
 */

typedef struct Obj45c4a0 {
    void *field_0;
    char pad_4[0x1c];
    void *field_20;
} Obj45c4a0;

extern int g_00a86730;
extern void __fastcall fn_45d840(void *p);
extern void __fastcall fn_45ee00(void *p);

void __fastcall t_45c4a0(Obj45c4a0 *self)
{
    fn_45d840(self->field_0);
    if (self->field_20 != 0) {
        fn_45ee00(self->field_20);
    }
    g_00a86730--;
    fn_45ee00(self);
}
