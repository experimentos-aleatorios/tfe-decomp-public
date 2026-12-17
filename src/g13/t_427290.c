/*
 * src/g13/t_427290.c -- Clean C reconstruction of 0x00427290 (169 B / 176 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00427290..0x00427339 (TU 13).
 * - Semantics: Calls two global setup routines (0x4585e0, 0x458630) with 0xa5c680,
 *   then for the entity in ECX resolves a linked entity through the world object
 *   table at 0xa366ac (stride 72, index at +0x1a, type word at +0x00), optionally
 *   calls 0x426e20, copies coords through 0x426fc0, and averages the three
 *   short fields at +0x14/+0x16/+0x18 with the linked entity's.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 176/176 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct WorldObj {
    short code;
    short pad02;
    short x;
    short y;
    char pad08[12];
    short f14;
    short f16;
    short f18;
    short link;
    char rest[0x2c];
} WorldObj; /* sizeof == 0x48 */

extern WorldObj *g_00a366ac;
extern char g_00a5c680[];

extern void __fastcall fn_4585e0(void *p);
extern void __fastcall fn_458630(void *p);
extern void __fastcall fn_426e20(void *a, void *b);
extern void __fastcall fn_426fc0(void *a, void *b, short c, short d, short e, short f);

void __fastcall t_427290(WorldObj *self)
{
    WorldObj *linked;

    fn_4585e0(g_00a5c680);
    fn_458630(g_00a5c680);

    linked = &g_00a366ac[self->link];

    if (linked->code != 12) {
        WorldObj *other = &g_00a366ac[linked->link];
        if (other->code == 12)
            fn_426e20(self, &linked->f14);
        fn_426fc0(&linked->f14, &self->f14, self->x, self->y, self->x, self->y);
    }

    self->f14 = (short)(self->f14 + (linked->f14 - self->f14) / 2);
    self->f16 = (short)(self->f16 + (linked->f16 - self->f16) / 2);
    self->f18 = (short)(self->f18 + (linked->f18 - self->f18) / 2);
}
