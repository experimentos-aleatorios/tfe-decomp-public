/*
 * probes/r_40cee0/cand.c -- Clean C reconstruction of 0x0040cee0 (151 B code / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040cee0..0x0040cf77 (TU 0, GAME).
 * - Semantics: Looks up AnimInfo flags indexed by self->f_2bc, then, when the
 *   supplied entity index is non-zero and g_00a37788[idx-1].flags bit 0 is set,
 *   forwards four mask bits to fn_40cd60.  Which four bits depends on bit 0x10000
 *   of self->f_248.
 * - Globals/structs: g_00a2fa00 (AnimInfo*), g_00a37788 (Entry12[]),
 *   Actor_40cd60.f_248 / Actor_40cd60.f_2bc.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

typedef struct Entry12 {
    unsigned char flags;
    unsigned char pad[11];
} Entry12;

typedef struct Actor_40cd60 {
    char pad0[0x248];
    unsigned int f_248;
    char pad24c[0x2bc - 0x24c];
    short f_2bc;
} Actor_40cd60;

extern AnimInfo *g_00a2fa00;
extern Entry12 g_00a37788[];

extern void __fastcall fn_40cd60(Actor_40cd60 *self, int enabled, int x, int frame, int variant, int column, int mirror, int lock);

void __fastcall t_40cee0(Actor_40cd60 *self, int enabled, int entity, int frame)
{
    unsigned int mask;
    int idx;

    mask = g_00a2fa00[self->f_2bc].field0;

    if (entity == 0)
        return;

    idx = entity - 1;
    if (!(g_00a37788[idx].flags & 1))
        return;

    if (self->f_248 & 0x10000) {
        fn_40cd60(self, enabled, idx, frame,
                  mask & 0x10000000u,
                  mask & 0x08000000u,
                  mask & 0x04000000u,
                  mask & 0x00200000u);
    } else {
        fn_40cd60(self, enabled, idx, frame,
                  mask & 0x80000000u,
                  mask & 0x40000000u,
                  mask & 0x20000000u,
                  mask & 0x00200000u);
    }
}