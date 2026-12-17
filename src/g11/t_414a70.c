/*
 * probes/r_414a70/cand.c -- Clean C reconstruction of 0x00414a70 (64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414a70..0x00414ab0 (TU 11, GAME).
 * - Semantics: Iterates a byte-counted array of short AnimInfo indices at
 *   this+0x32 (count at this+0x2D). For each index < g_00a36632, clears bits
 *   0x00400C00 in g_00a2fa00[index].field0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[4];
    short flags;
    unsigned char padA[26];
} AnimInfo;

typedef struct Unk414a70 {
    unsigned char pad0[0x2D];
    unsigned char count;
    unsigned char pad2E[4];
    short indices[1];
} Unk414a70;

extern AnimInfo *g_00a2fa00;
extern short g_00a36632;

void __fastcall t_414a70(Unk414a70 *self)
{
    int i;
    unsigned int idx;

    i = 0;
    if (self->count <= 0) {
        return;
    }

    do {
        idx = (unsigned short)self->indices[i];
        if ((int)idx < (int)g_00a36632) {
            g_00a2fa00[idx].field0 &= 0xFFBFF3FFu;
        }
        i++;
    } while (i < (int)(unsigned char)self->count);
}
