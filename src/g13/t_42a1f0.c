/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0042a1f0 (286 B), TU 13, GAME.
 * Semantics: Per-tick object update. Checks AnimInfo flags for object's
 * type index; if flag 0x20000000 clear, calls fn_42cf60 and deactivates.
 * Otherwise manages a spawn countdown: on expiry spawns child via
 * fn_424b60 with randomized fields from fn_418dd0, resets countdown.
 */
#include <stddef.h>

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

typedef struct Obj {
    short field_00;
    unsigned char pad02[2];
    short field_04;
    short field_06;
    unsigned char pad08[0x0C];
    unsigned char field_14[1];
    unsigned char pad15[1];
    short field_16;
    unsigned char pad18[0x0E];
    short field_26;
    short field_28;
    unsigned char pad2A[2];
    short field_2c;
    unsigned char pad2E[2];
    short field_30;
    unsigned char pad32[6];
    short field_38;
    unsigned char pad3A[4];
    short field_3e;
    unsigned char pad40[4];
    unsigned int field_44;
} Obj;

extern AnimInfo *g_00a2fa00;
extern int __fastcall fn_418dd0(void);
extern Obj *__fastcall fn_424b60(void *pos, int type, int a3, int idx);
extern void __fastcall fn_42cf60(int idx);

void __fastcall t_42a1f0(Obj *obj)
{
    int idx;
    Obj *child;
    unsigned int *p;

    idx = obj->field_04;
    p = &((unsigned int *)g_00a2fa00)[idx * 9 - 8];
    if (*p & 0x20000000) {
        if (obj->field_3e == 0) {
            child = fn_424b60(obj->field_14, 0x1c, 0, idx);
            if (child != 0) {
                child->field_44 =
                    (unsigned int)((fn_418dd0() & 0xF) + 0x50) |
                    ((unsigned int)((fn_418dd0() & 0xF) + 0x50) << 8) |
                    ((unsigned int)((fn_418dd0() & 0xF) + 0xE6) << 16);

                child->field_3e = (short)((fn_418dd0() & 0x1F) + 0x55);
                child->field_06 = child->field_3e;

                child->field_38 = (short)((fn_418dd0() & 3) + 2);
                child->field_16 = (short)(child->field_16 - (short)(fn_418dd0() & 0x7F));
                child->field_26 = (short)(fn_418dd0() & 3);
                child->field_2c = (short)((fn_418dd0() & 0x14) + 0x14);
                child->field_28 = (short)fn_418dd0();

                if (fn_418dd0() & 1) {
                    child->field_30 = (short)(0xFFFFFDA5 - (fn_418dd0() & 0xFF));
                } else {
                    child->field_30 = (short)((fn_418dd0() & 0xFF) + 0x25B);
                }
            }

            obj->field_3e = (short)((fn_418dd0() & 7) + 1);
        }

        obj->field_3e--;
    } else {
        fn_42cf60(idx);
        obj->field_00 = 0;
    }
}
