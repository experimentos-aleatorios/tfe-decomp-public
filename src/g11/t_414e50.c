/*
 * probes/r_414e50/READABLE.c -- Clean C reconstruction of 0x00414e50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00414e50..0x00414fa0 (336 B, TU 11, GAME).
 * - Semantics: If the second argument overlaps obj->flags28, call fn_4149a0
 *   with the fourth argument, and also with the fifth when bit 0x800 is set.
 *   Otherwise, if the third argument overlaps obj->mask24, clear visibility
 *   and render flags on indexed 0x24-byte entries in g_00a2fa00, skipping
 *   index g_00a36632. param4 selects which additional bits are cleared.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 336/336 B, 0 differing bytes, 10 relocs, lawcheck CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Entry24 {
    unsigned int flags;          /* +0x00 */
    unsigned char pad4[0x20];    /* +0x04..+0x23 */
} Entry24; /* sizeof == 0x24 */

typedef struct Obj414e50 {
    unsigned char pad0[0x24];    /* +0x00 */
    unsigned int mask24;         /* +0x24 */
    unsigned int flags28;        /* +0x28 */
    unsigned char pad2c;         /* +0x2c */
    unsigned char count2d;       /* +0x2d */
    unsigned char pad2e[4];      /* +0x2e */
    unsigned short indices[1];   /* +0x32, variable length */
} Obj414e50;

extern Entry24 *g_00a2fa00;
extern short g_00a36632;

extern void __fastcall fn_4149a0(int arg);

void __fastcall t_414e50(Obj414e50 *obj, int param2, int param3, int param4, int param5)
{
    int i;

    if (param2 & obj->flags28) {
        fn_4149a0(param4);
        if (obj->flags28 & 0x800) {
            fn_4149a0(param5);
        }
        return;
    }

    if (!(obj->mask24 & param3)) {
        return;
    }

    for (i = 0; i < obj->count2d; i++) {
        if ((int)obj->indices[i] == (int)g_00a36632) {
            continue;
        }

        if ((g_00a2fa00[obj->indices[i]].flags & 0x01000000) &&
            (g_00a2fa00[obj->indices[i]].flags & 0x4000)) {
            g_00a2fa00[obj->indices[i]].flags &= ~0x01000000u;
        }

        if ((g_00a2fa00[obj->indices[i]].flags & 0x00800000) &&
            (g_00a2fa00[obj->indices[i]].flags & 0x1000)) {
            g_00a2fa00[obj->indices[i]].flags &= ~0x00800000u;
        }

        if (param4 == 0) {
            g_00a2fa00[obj->indices[i]].flags &= ~0x00400c00u;
        }

        if (param4 & 1) {
            g_00a2fa00[obj->indices[i]].flags &= ~0x00000800u;
        }

        if (param4 & 2) {
            g_00a2fa00[obj->indices[i]].flags &= ~0x00400000u;
        }

        if (param4 & 4) {
            g_00a2fa00[obj->indices[i]].flags &= ~0x00000400u;
        }

        if (param4 & 8) {
            g_00a2fa00[obj->indices[i]].flags &= ~0x00080000u;
        }
    }
}
