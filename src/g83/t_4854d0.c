/*
 * probes/r_4854d0/READABLE.c -- Clean C reconstruction of 0x004854d0 (74 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004854d0..0x0048551a (TU 83, GAME).
 * - Semantics: __fastcall initializer/constructor-like function. Takes object in ECX,
 *   initializes five vtable-like function pointers at +0x00..+0x10, zeros several
 *   fields (+0x14, +0x68, +0x6c, +0x78, +0x7c, +0x80), sets +0x70 to fn_4aaa30 and
 *   +0x74 to 0x77, and returns the object.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj4854d0 {
    void (*f0)(void);
    void (*f4)(void);
    void (*f8)(void);
    void (*fc)(void);
    void (*f10)(void);
    int field14;
    char pad18[0x68 - 0x18];
    int field68;
    int field6c;
    void (*f70)(void);
    int field74;
    int field78;
    int field7c;
    int field80;
} Obj4854d0;

extern void fn_485520(void);
extern void fn_485570(void);
extern void fn_485540(void);
extern void fn_4855a0(void);
extern void fn_485650(void);
extern void fn_4aaa30(void);

Obj4854d0 *__fastcall t_4854d0(Obj4854d0 *self)
{
    self->f0 = fn_485520;
    self->f4 = fn_485570;
    self->f8 = fn_485540;
    self->fc = fn_4855a0;
    self->f10 = fn_485650;
    self->field68 = 0;
    self->field6c = 0;
    self->field14 = 0;
    self->f70 = fn_4aaa30;
    self->field74 = 0x77;
    self->field78 = 0;
    self->field7c = 0;
    self->field80 = 0;
    return self;
}
