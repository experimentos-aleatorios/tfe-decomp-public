#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef struct Vec2 { int x; int y; } Vec2;
typedef struct Scene60 { unsigned char pad[0x60]; } Scene60;

extern Vec2 g_00546b60, g_00546b68, g_00546b70;
extern short g_00546b96, g_00546b98, g_00546b9e, g_00546ba0, g_00546ba6, g_00546ba8, g_00546bae, g_00546bb0, g_00546bb2, g_00546bb4;
extern int g_00546bb8, g_00546bbc;
extern Scene60 g_00546bd8;
extern int g_00546c38, g_00546c3c, g_00546c40, g_00546c48;
extern int g_005d9418, g_005d941c, g_005d9420;

extern void __fastcall fn_40bd90(Scene60 *scene, Vec2 *v, int *acc);
extern void __fastcall fn_425b80(int *acc);
extern void __fastcall fn_45ef80(int *acc, short *out, float scale);
extern void __fastcall fn_425bb0(Vec2 *v, short *a, short *b);
extern void __fastcall fn_45f2c0(void);

Vec2 *__fastcall t_458de0(Vec2 *va, Vec2 *vb, Vec2 *v1, Vec2 *v2,
                          short *out1, short *out2, short *out3, short *out4,
                          int unused5, int *out5, int *out6)
{
    int ret;
    int s_bb2, s_bae, s_bb0;

    g_00546b60.x = va->x; g_00546b60.y = va->y;
    g_00546b68.x = vb->x; g_00546b68.y = vb->y;
    g_00546b70.x = v1->x; g_00546b70.y = v1->y;

    fn_40bd90(&g_00546bd8, &g_00546b60, &g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546bae = (short)g_005d9420;
    fn_45ef80(&g_005d9418, &g_00546b96, 1.0f);
    fn_425bb0(&g_00546b70, &g_00546ba6, &g_00546bb2);
    fn_425bb0(&g_00546b68, &g_00546b9e, &g_00546bb0);
    g_00546bb8 = g_005d9420 / 4;
    fn_45f2c0();

    ret = g_00546bbc;
    out1[0] = g_00546b96; out1[1] = g_00546b98;
    out2[0] = g_00546b9e; out2[1] = g_00546ba0;
    out3[0] = g_00546ba6; out3[1] = g_00546ba8;
    *out6 = g_00546c48;

    s_bae = g_00546bae;
    g_00546b60.x = v2->x;
    s_bb0 = g_00546bb0;
    s_bb2 = g_00546bb2;
    g_00546b60.y = v2->y;

    fn_40bd90(&g_00546bd8, &g_00546b60, &g_005d9418);
    g_005d9418 += g_00546c38;
    g_005d941c += g_00546c3c;
    g_005d9420 += g_00546c40;
    g_00546bae = (short)g_005d9420;
    fn_45ef80(&g_005d9418, &g_00546b96, 1.0f);
    g_00546bb8 = g_005d9420 / 4;
    out4[0] = g_00546b96; out4[1] = g_00546b98;
    {
        int tmp = g_00546c48;
        int cur_bae;
        int sum;
        *out6 = tmp | *out6;
        g_00546bb0 = (short)s_bb0;
        cur_bae = g_00546bae;
        sum = (short)s_bb2;
        sum += (short)cur_bae;
        g_00546bb4 = (short)cur_bae;
        sum += (short)s_bae;
        sum += (short)s_bb0;
        g_00546bae = (short)s_bae;
        sum = sum / 4;
        g_00546bb2 = (short)s_bb2;
        sum = sum / 4;
        g_00546bb8 = sum;
        *out5 = sum;
    }
    return (Vec2 *)ret;
}
