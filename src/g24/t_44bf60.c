#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES: 0x0044bf60 - __fastcall (ecx=self), frame 0x28, returns int in eax. */
typedef unsigned char u8;

typedef struct Entity {
    char pad0[0x200];
    int field_200;
    int field_204;
    int field_208;
    char pad20c[0x3c];
    unsigned int field_248;
    unsigned int field_24c;
    char pad250[0x66];
    short field_2b6;
    short field_2b8;
    char pad2ba[0x6];
    short field_2c0;
    char pad2c2[0x2];
    short field_2c4;
    char pad2c6[0x2b];
    u8 field_2f1;
    char pad2f2[0x13];
    u8 field_305;
} Entity;

extern int g_00a2d7ec;
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern short g_00a5c660;
extern short g_00a5c662;
extern short g_00a5c664;
extern short g_00a5c668;
extern short g_00a5c66a;
extern unsigned int g_00a5c7b4;
extern int g_00a69338;

extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern int __fastcall fn_441530(int a, int b);

int __fastcall t_44bf60(Entity *self)
{
    short tbl[4][4];
    int i, r, scale, angle, t, s1, s2, bx, dx, a2, b2;
    short c1, c2, flag;

    if (self->field_2f1 & 7)
        return g_00a2d7ec;
    if (self->field_2c0 <= 50 && (self->field_248 & 0x800))
        return g_00a2d7ec;
    if (self->field_204 > 0)
        return g_00a2d7ec;
    if (self->field_24c & 1)
        return g_00a2d7ec + 0x40;
    if ((self->field_248 & 2) && (self->field_248 & 4))
        return g_00a2d7ec + 0x100;

    /* heading scaled to 16.4 fixed-point, then 1/8-pixel position */
    angle = (g_00a5c66a + 0x400) & 0xfff;
    bx = self->field_200 >> 8;
    t = self->field_2c4 - 0x18;
    dx = self->field_208 >> 8;

    s1 = (int)fn_40d010(angle * 16) * t >> 14;
    s2 = (int)fn_40cff0(angle * 16) * t >> 14;


    /* four corners: [i][0] = left/right, [i][1] = near/far, [i][2] = depth */
    c1 = 0xffec;
    {
        short *w = &self->field_2b6;
        c1 -= w[1];
        c1 -= w[0];
    }
    tbl[0][1] = tbl[1][1] = c1;
    c2 = (short)(self->field_204 >> 4);
    flag = g_00a5c7b4 & 0x1000;
    tbl[2][1] = tbl[3][1] = c2;
    tbl[0][0] = tbl[2][0] = (short)(-(bx + s1));
    tbl[0][2] = tbl[2][2] = (short)(dx + s2);
    tbl[1][0] = tbl[3][0] = (short)(s1 - bx);
    tbl[1][2] = tbl[3][2] = (short)(dx - s2);

    /* scale factor: 0 when a flag is set, else 10/50 depending on a counter */
    if (flag)
        scale = 0;
    else
        scale = (g_00a69338 > 100) ? 50 : 10;

    a2 = -g_00a5c66a << 4;
    b2 = -g_00a5c668 << 4;

    s1 = (int)fn_40d010(a2) * scale >> 14;
    s2 = (int)fn_40cff0(a2) * scale >> 14;
    r = (int)fn_40cff0(b2);
    if (r != 0)
        r = (int)fn_40d010(b2) * scale / (int)fn_40cff0(b2);

    g_00a2d880 = s1 - g_00a5c660;
    g_00a2d884 = -(r + g_00a5c662);
    g_00a2d888 = s2 - g_00a5c664;

    /* probe the four corner triplets; 0x80 is the "blocked" code */
    {
        short *p = &tbl[0][0];
        for (i = 0; i < 4; i++, p += 4) {
            g_00a2d890 = p[0];
            g_00a2d894 = p[1];
            g_00a2d898 = p[2];
            r = fn_441530(0x10, p[1]);
            if (r == 0x80) {
                if (self->field_305 == 4)
                    return g_00a2d7ec + 0x100;
                return g_00a2d7ec + 0xf0;
            }
            if (r != 0)
                return g_00a2d7ec + 0x100;
        }
    }
    return g_00a2d7ec;
}
