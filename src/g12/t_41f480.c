/*
 * src/g12/t_41f480.c -- Clean C reconstruction of 0x0041f480 (96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041f480..0x0041f4e0 (TU 12, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj {
    unsigned char pad0[0x250];
    unsigned int field_250;
    unsigned char pad1[0x305 - 0x254];
    unsigned char field_305;
    unsigned char pad2[0x309 - 0x306];
    unsigned char field_309;
} Obj;

extern int *g_004b5c58;
extern int g_00a2d810;

int __fastcall t_41f480(Obj *self)
{
    if (*g_004b5c58 & 0x202000)
        return 0;
    if (!g_00a2d810)
        return 0;
    if (self->field_250 & 0x2000)
        return 0;
    if (self->field_309 == 0x35 || self->field_309 == 0x37 ||
        self->field_309 == 0x34 || self->field_309 == 0x36)
        return 0;
    if (self->field_305 == 0x10 || self->field_305 == 0x11 ||
        self->field_305 == 0x13)
        return 0;
    return 1;
}
