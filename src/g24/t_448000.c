/*
 * Probe r_448000 (0x00448000) -- candidate
 * PORT NOTES:
 * - Target PC.EXE VA 0x00448000, TU24 GAME.
 * - Updates a short value through a pointer, sets an object flag when the
 *   delta exceeds a threshold and the object's class is not in a table,
 *   then calls fn_4412f0 to refine the value.
 */
#include <stdlib.h>

typedef struct Obj {
    char pad0[0x0c];
    short field_0c;
    char pad0e[2];
    short field_10;
    char pad12[0x0c];
    short field_1e;
    char pad20[8];
    unsigned int flags_28;
    unsigned char field_2c;
    unsigned char field_2d;
    char pad2e[6];
    short field_34;
} Obj;

extern short g_00a2fadc[];
extern int __fastcall fn_4412f0(int a, int b, int c, short *buf);

int __fastcall t_448000(Obj *obj, short *p, short a3, short a4, short a5)
{
    short v;
    short tmp[8];

    v = (short)(*p + a4);
    if (a5 != 0 && abs((int)v - (int)a3) > (int)a5) {
        if (!(obj->field_2c & 8)) {
            short cval;
            short *q;

            cval = obj->field_1e;
            q = g_00a2fadc;
            while ((int)q < (int)(g_00a2fadc + 6)) {
                if (cval != 0) {
                    if (cval == *q)
                        return 0;
                }
                q++;
            }
        }
        obj->flags_28 |= 0x04000000u;
    } else {
        *p = v;
    }

    if (obj->field_0c > 0 && obj->field_10 > 0) {
        if (fn_4412f0(0, obj->field_0c, obj->field_10, tmp) != 0) {
            short r = tmp[2];
            if (obj->field_2d == 1) {
                obj->field_34 = r;
                obj->field_2d = 2;
            }
            if (obj->field_2d == 2)
                obj->field_34 = r;
        }
    }

    return 0;
}
