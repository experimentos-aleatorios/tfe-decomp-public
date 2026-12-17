/*
 * probes/r_44ce00/READABLE.c -- Clean C reconstruction of 0x0044ce00..0x0044cf50 (324 B code / 336 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044ce00..0x0044cf50 (324 B code / 336 B span, merged census rows
 *   0x0044ce00 [48 B] + 0x0044ce30 [288 B], TU 24, GAME).
 * - Semantics: Scans the 432-entry item pointer table g_00a312e4[] for active pickup items
 *   within |dy| <= 128 and dx^2 + dz^2 < 4096 of player g_004c6560; checks line-of-sight via
 *   fn_441530(4) using g_00a2d880..g_00a2d898 and invokes fn_44c4a0(g_004c6560) when clear.
 *   Then updates the 2-entry Obj24 table g_00a365a4[] via fn_44ca50 / fn_44cc80.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 336/336 B merged span (324 B code), 0 differing bytes, 18/18 relocs exact,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <stdlib.h>

typedef struct Item44ce00 {
    unsigned char pad_00[0x0c];
    short x_0c;
    short y_0e;
    short z_10;
    unsigned char pad_12[0x12];
    unsigned int flags_24;
    unsigned char pad_28[4];
    unsigned char flags_2c;
} Item44ce00;

typedef struct Player44ce00 {
    unsigned char pad_00[0x14];
    Item44ce00 *target_14;
    unsigned char pad_18[0x1e8];
    int x_200;
    int y_204;
    int z_208;
} Player44ce00;

typedef struct Obj24_44ce00 {
    short active_00;
    unsigned char pad_02[0x16];
} Obj24_44ce00;

extern Player44ce00 *g_004c6560;
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern Item44ce00 *g_00a312e4[432];
extern Obj24_44ce00 g_00a365a4[2];

extern int __fastcall fn_441530(int flag);
extern void __fastcall fn_44c4a0(Player44ce00 *p);
extern short __fastcall fn_44ca50(Obj24_44ce00 *o);
extern void __fastcall fn_44cc80(Obj24_44ce00 *o);

void __fastcall t_44ce00(void)
{
    int i;

    for (i = 0; i < 432; i++) {
        Item44ce00 *it = g_00a312e4[i];
        if (it != 0 && (it->flags_24 & 4) && (it->flags_2c & 2) && (it->flags_2c & 1)) {
            int dx = (g_004c6560->x_200 >> 8) - it->x_0c;
            int dy = (g_004c6560->y_204 >> 4) - it->y_0e;
            int dz = (g_004c6560->z_208 >> 8) - it->z_10;

            if (abs(dy) <= 0x80 && dx * dx + dz * dz < 0x1000) {
                g_00a2d880 = -it->x_0c;
                g_00a2d884 = it->y_0e;
                g_00a2d888 = it->z_10;
                g_00a2d890 = -(g_004c6560->x_200 >> 8);
                g_00a2d894 = (g_004c6560->y_204 >> 4) - 0x32;
                g_00a2d898 = g_004c6560->z_208 >> 8;
                if (fn_441530(4) == 0) {
                    g_004c6560->target_14 = it;
                    fn_44c4a0(g_004c6560);
                }
            }
        }
    }

    for (i = 0; i < 2; i++) {
        if (g_00a365a4[i].active_00 != 0 && fn_44ca50(&g_00a365a4[i]) != 0) {
            fn_44cc80(&g_00a365a4[i]);
        }
    }
}
