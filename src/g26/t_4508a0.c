/* PORT NOTES:
 * Target: PC.EXE VA 0x004508a0 (TU 26, GAME).
 * Direct callers: 1.
 * __fastcall (ecx = self). Frame 0x14.
 * Nested branch structure mirrors the target CFG: the h2 path is fully
 * inlined inside the d1 branch and the h1 path falls through after it.
 */
typedef struct AnimInfo {
    unsigned int field0;
    unsigned int field4;
    unsigned short pad8;
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

typedef struct Info16 {
    unsigned int flags;
    short anim_idx;
    short pad06;
    short h1;
    short h2;
    char pad[4];
} Info16;

typedef struct Obj4508a0 {
    short field_00;
    short field_02;
    char pad_04[0x10];
    short pos_x;
    short pos_y;
    short pos_z;
    short field_1a;
    char pad_1c[0x08];
    short vel_x;
    short pad_26;
    short vel_z;
    char pad_2a[0x16];
    int field_40;
    int field_44;
} Obj4508a0;

extern AnimInfo *g_00a2fa00;
extern short g_00a37c6a;
extern short g_00a5c660;
extern short g_00a5c664;

extern int __fastcall fn_418d80(void);
extern int __fastcall fn_41ae40(int x);
extern void __fastcall fn_424b60(void *pos, int type, int a, int b);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern int __fastcall fn_4412f0(int a1, int x, int z, Info16 *out);
extern void __fastcall fn_4507e0(void *p);
extern void __fastcall fn_450820(Obj4508a0 *self);
extern void __fastcall fn_450860(Obj4508a0 *self);

void __fastcall t_4508a0(Obj4508a0 *self)
{
    Info16 info;
    int has_h2;

    if (self->field_00 != 7) {
        return;
    }

    if (self->field_40 == 8) {
        short *pos;
        int dist;

        pos = &self->pos_x;
        {
            int dx = g_00a5c660 + *pos;
            int dz = self->pos_z + g_00a5c664;
            dist = fn_41ae40(dx * dx + dz * dz);
        }
        if (dist < 500) {
            dist = 1;
        } else {
            dist = (dist - 400) / 100;
        }
        fn_42e740((int)g_00a37c6a, 0x2666 / dist, 2, 0);
        fn_424b60(pos, 8, self->field_44, (fn_418d80() & 0x3f) + 0x100);
        self->field_1a = 2;
        fn_424b60(pos, 7, self->field_44, 0);
        self->field_40 = 0;
    }

    self->field_40++;
    if ((short)(self->vel_x | self->vel_z) == 0) {
        self->field_02 = 0;
        return;
    }

    self->pos_x -= self->vel_x;
    self->pos_z -= self->vel_z;

    if (fn_4412f0(0, -(int)self->pos_x, (int)self->pos_z, &info) == 0) {
        self->field_02 = 0;
        return;
    }

    if (g_00a2fa00[info.anim_idx].field4 & 0x20000000) {
        int neg_y;
        int d1;
        int d2;
        int has_h1;

        neg_y = -(int)self->pos_y;
        d1 = d2 = 10000;
        if (info.flags & 0x4000) {
            d1 = abs((int)info.h1 - neg_y);
        }
        if (info.flags & 0x1000) {
            d2 = abs((int)info.h2 - neg_y);
        }
        has_h1 = info.flags & 0x4000;
        has_h2 = info.flags & 0x1000;

        if (d1 > 48) {
            if (!has_h1 || neg_y <= (int)info.h1) {
                if (d2 > 48) {
                    if (!has_h2 || neg_y <= (int)info.h2) {
                        self->field_02 = 0;
                        return;
                    }
                }
                self->pos_y = (short)-(int)info.h2;
                if (info.flags & 0x10000000) {
                    if (info.flags & 0x08000000) {
                        fn_450860(self);
                    } else {
                        fn_450820(self);
                    }
                } else if (info.flags & 0x08000000) {
                    fn_4507e0(self);
                }
                return;
            }
        }

        self->pos_y = (short)-(int)info.h1;
        if (info.flags & 0x80000000) {
            if (info.flags & 0x40000000) {
                fn_450860(self);
            } else {
                fn_450820(self);
            }
        } else if (info.flags & 0x40000000) {
            fn_4507e0(self);
        }
        return;
    }

    self->field_02 = 0;
}
