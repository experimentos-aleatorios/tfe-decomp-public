/*
 * probes/r_42b460/READABLE.c
 *
 * MATCHED: 0x0042b460..0x0042b5e0 (373 B code / 384 B span, TU g13)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 8/8 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Merged 0xCC mid-instruction false-split (`0x0042b460..0x0042b52e` + `0x0042b52e..0x0042b5e0`,
 *   where `80 cc d0` = `or ah, 0xd0` had `0xcc` as its ModR/M byte).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Order of chained assignment `v[0].x = v[2].x = ...` (and `.y`) controls store order
 *   (`[esp+0x20]` before `[esp+0x10]`), and `if (p->f3e != 0) { ... } else { p->active_00 = 0; }`
 *   matches the `je 0x42b5cc` branch layout.
 */

typedef struct SVector {
    short x;
    short y;
    short z;
    short pad;
} SVector;

typedef struct Sub42b460 {
    unsigned char pad_00[0x30];
    void *arr_30[16];
} Sub42b460;

typedef struct Obj42b460 {
    short active_00;
    short pad_02;
    short idx_04;
    short pad_06;
    Sub42b460 *sub_08;
    unsigned char pad_0c[8];
    unsigned char field_14[8];
    short f1c;
    short f1e;
    short f20;
    unsigned char pad_22[0x1c];
    short f3e;
} Obj42b460;

extern int g_00a2d814;
extern unsigned short g_00a365e2;
extern unsigned short g_00a3661a;

extern void __fastcall fn_40c460(void *a, void *b);
extern short __fastcall fn_40cff0(int angle);
extern short __fastcall fn_40d010(int angle);
extern void __fastcall fn_422d50(Obj42b460 *p);
extern void __fastcall fn_425880(
    SVector *v1, SVector *v3, SVector *v0, SVector *v2,
    unsigned int color, unsigned int uv0, unsigned int uv1,
    unsigned int uv2, unsigned int uv3, int ot
);

void __fastcall t_42b460(Obj42b460 *p)
{
    SVector v[4];
    Sub42b460 *sub;
    int i, u0, u1, angle;

    sub = p->sub_08;
    if (p->f3e != 0) {
        fn_40c460(sub->arr_30[p->idx_04], p->field_14);
        p->f1c += 0x10;
        p->f1e += 0x10;
        p->f20 += 0x10;

        v[0].z = -10;
        v[1].z = -10;
        v[2].z = 10;
        v[3].z = 10;
        v[1].x = 0;
        v[3].x = 0;
        v[3].y = -64;
        v[1].y = -64;

        fn_422d50(p);

        u0 = 0xc0;
        u1 = 0xcf;
        angle = 0x71c;
        for (i = 0; i < 4; i++) {
            v[0].x = v[2].x = (short)((-fn_40d010(angle) * 64) >> 14);
            v[0].y = v[2].y = (short)((-fn_40cff0(angle) * 64) >> 14);

            fn_425880(
                &v[1], &v[3], &v[0], &v[2],
                0x808080,
                ((unsigned int)g_00a3661a << 16) | 0xdf00 | u0,
                (((unsigned int)g_00a365e2 + 0xffff) << 16) | 0x20d000 | u0,
                0xdf00 | u1,
                0xd000 | u1,
                g_00a2d814
            );

            u0 = u1;
            u1 += 0x10;
            if (u1 >= 0x100) {
                u1 = 0xff;
            }
            v[1] = v[0];
            v[3] = v[2];
            angle += 0x71c;
        }
    } else {
        p->active_00 = 0;
    }
}
