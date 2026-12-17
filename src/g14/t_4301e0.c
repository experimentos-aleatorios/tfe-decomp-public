/*
 * probes/r_4301e0/READABLE.c -- Clean C reconstruction of 0x004301e0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004301e0..0x004302c1 (225 B, TU 14, GAME).
 * - Semantics: If src is NULL, returns. Copies src xyz shorts to a local
 *   Vec3s, transforms via fn_458780(g_00a5c6a0, &local, out). Computes
 *   screen-space shorts: ((out[i]>>1) - camera_i) for x/y/z using globals
 *   g_00a5c660/g_00a5c662/g_00a5c664. Computes scale = arg2*3, clamped to
 *   0x100. If arg1 != 0, calls fn_42e740(g_00a37c8a, 0x2666, 2, 0) then
 *   fn_424b60(&local, 0x1e, self->field_254, scale); else calls
 *   fn_424b60(&local, 0x1d, self->field_254, scale).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Vec3s {
    short x;
    short pad0;
    short y;
    short pad1;
    short z;
    short pad2;
} Vec3s;

typedef struct Obj4301e0 {
    unsigned char pad[0x254];
    int field_254;
} Obj4301e0;

extern int g_00a5c660;
extern short g_00a5c662;
extern int g_00a5c664;
extern short g_00a37c8a;
extern unsigned char g_00a5c6a0[];

extern void __fastcall fn_458780(void *obj, Vec3s *in, void *out);
extern void __fastcall fn_42e740(int a, int b, int c, int d);
extern void __fastcall fn_424b60(void *vec, int flags, int obj, int scale);

void __fastcall t_4301e0(Obj4301e0 *self, Vec3s *src, int arg1, int arg2)
{
    short local[3];
    short pad;
    int out[4];

    (void)pad;

    if (src == 0)
        return;

    local[0] = src->x;
    local[1] = src->y;
    local[2] = src->z;

    fn_458780(g_00a5c6a0, (Vec3s *)local, out);

    local[0] = (short)((out[0] >> 1) - g_00a5c660);
    local[1] = (short)((out[1] >> 1) - g_00a5c662);
    local[2] = (short)((out[2] >> 1) - g_00a5c664);

    {
        int scale = arg2 * 3;
        if (scale > 0x100)
            scale = 0x100;

        if (arg1 != 0) {
            fn_42e740((int)g_00a37c8a, 0x2666, 2, 0);
            fn_424b60(local, 0x1e, self->field_254, scale);
        } else {
            fn_424b60(local, 0x1d, self->field_254, scale);
        }
    }
}
