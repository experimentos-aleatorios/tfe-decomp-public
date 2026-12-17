/*
 * probes/r_4624b0/READABLE.c -- Clean C reconstruction of 0x004624b0 (64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004624b0..0x004624f0 (TU 27, GAME).
 * - Semantics: Calls fn_465ab0 with global g_005e96e8 and self->field14->field0c,
 *   stores result in self->field0. Increments g_005e8ed8 and g_006aebf4, adds
 *   self->field18 to g_007a1884. Returns self->field0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj4624b0 {
    int field0;
    char pad4[0x10];
    struct Obj4624b0Sub *field14;
    int field18;
} Obj4624b0;

typedef struct Obj4624b0Sub {
    char pad0[0x0c];
    int field0c;
} Obj4624b0Sub;

extern char g_005e96e8[];
extern int g_005e8ed8;
extern int g_007a1884;
extern int g_006aebf4;
extern int __fastcall fn_465ab0(void *a, int b);

int __fastcall t_4624b0(Obj4624b0 *self)
{
    self->field0 = fn_465ab0(g_005e96e8, self->field14->field0c);
    g_005e8ed8++;
    g_007a1884 += self->field18;
    g_006aebf4++;
    return self->field0;
}
