/*
 * src/g26/t_44f7b0.c -- Clean C reconstruction of 0x0044f7b0 (178 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044f7b0..0x0044f870 (TU 26, GAME), __fastcall(self).
 * - Semantics: Selects two fixed-point FOV/frustum angles based on bit 0x20000
 *   of *g_004b5c58, evaluates fixed-point sin/cos via fn_40cff0 / fn_40d010 (>> 6),
 *   and stores the mirrored clipping plane normals into self (+0xb0..+0xbc, +0xe0..+0xec).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int *g_004b5c58;
extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);

struct Obj44f7b0 {
    char pad[0xb0];
    short f_b0; short f_b2; short f_b4; short f_b6;
    short f_b8; short f_ba; short f_bc;
    char pad_be[0xe0 - 0xbe];
    short f_e0; short f_e2; short f_e4; short f_e6;
    short f_e8; short f_ea; short f_ec;
};

void __fastcall t_44f7b0(struct Obj44f7b0 *self)
{
    int a1, a2, s1, c1, s2, c2;
    a1 = 0x1555;
    a2 = 0x18e3;
    if (*g_004b5c58 & 0x20000) { a1 = 0x2aaa; a2 = 0x2e38; }
    s1 = (short)fn_40cff0(a1) >> 6;
    c1 = (short)fn_40d010(a1) >> 6;
    s2 = (short)fn_40cff0(a2) >> 6;
    c2 = (short)fn_40d010(a2) >> 6;
    self->f_bc = (short)-s1;
    self->f_b4 = (short)-s1;
    self->f_b0 = (short)-c1;
    self->f_b8 = (short)c1;
    self->f_ec = (short)-s2;
    self->f_e4 = (short)-s2;
    self->f_e0 = (short)-c2;
    self->f_e8 = (short)c2;
}
