#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES:
 * Target: PC.EXE VA 0x00429660..0x00429c30 (TU 13, GAME).
 * Semantics: per-tick state machine for a screen-effect WorldObj (states 0..5).
 *   The early path clears/recomputes the owner when the owner is in a blocked
 *   state, otherwise caches the owner position/angle, dispatches the state, and
 *   draws two overlays when owner flag 0x40000 is set.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * STATUS: early path, prologue and state 0 already match; iterating on the
 *   register/width choices in states 1..5.
 */
typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[4];
    short field8;
    unsigned char padA[26];
} AnimInfo;

typedef struct Obj44bc20 {
    unsigned char pad0[0x18];
    int field18;
    unsigned char pad1[0x1e4];
    int field200;
    int field204;
    int field208;
    unsigned char pad20c[0x24];
    short field230;
    unsigned char pad232[2];
    short field234;
    short field236;
    unsigned char pad238[0x10];
    unsigned int flags248;
    unsigned int flags24c;
    unsigned int flags250;
    unsigned char pad254[0x68];
    short field2bc;
    unsigned char pad2be[0x34];
    unsigned char id2f2;
    unsigned char pad2f3[0x12];
    unsigned char key305;
    unsigned char prev306;
    unsigned char pad307[1];
    unsigned char prev308;
    unsigned char key309;
} Obj44bc20;

typedef struct WorldObj {
    short code;
    short pad02;
    short f04;
    short f06;
    Obj44bc20 *owner;
    unsigned char pad0c[8];
    short f14;
    short f16;
    short f18;
    short link;
    short f1c;
    short f1e;
    short f20;
    short pad22;
    short f24;
    short f26;
    short f28;
    short pad2a;
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[6];
    short f38;
    short pad3a;
    short f3c;
    short f3e;
    int f40;
    int f44;
} WorldObj;

extern int g_004c651c;
extern Obj44bc20 *g_00a2d660[];
extern int g_00a2d7ec;
extern AnimInfo *g_00a2fa00;
extern short g_00a37cc8;
extern short g_00a37cca;
extern short g_00a37cd4;

extern void __fastcall fn_40ca20(Obj44bc20 *obj, int dir);
extern void __fastcall fn_410ff0(Obj44bc20 *obj, int a2);
extern void __fastcall fn_425720(WorldObj *self, int a2, int a3, int a4);
extern void __fastcall fn_42e5f0(int owner, int idx);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_42f560(Obj44bc20 *obj, int a2, int a3);
extern void __fastcall fn_4412f0(Obj44bc20 *obj, int x, int z, void *out);
extern void __fastcall fn_44cf90(Obj44bc20 *obj);

void __fastcall t_429660(WorldObj *self)
{
    Obj44bc20 *obj;
    unsigned char id;
    int five;
    int out[4];
    int v;
    unsigned char i;
    int dx;
    int dz;

    obj = self->owner;
    id = obj->id2f2;
    if (id == 0x0e || id == 0x07 || id == 0x08) {
        goto main_path;
    }
    if ((obj->flags248 & 0x780000u) != 0) {
        goto clear_path;
    }
    if ((self->owner->flags248 & 0x40000u) != 0) {
        goto main_path;
    }

clear_path:
    self->code = 0;
    self->owner->field236 = 0;
    self->owner->flags24c &= ~0x20000u;
    self->owner->flags24c &= ~0x10u;
    fn_4412f0(self->owner, self->owner->field200 >> 8,
              self->owner->field208 >> 8, out);
    self->owner->field2bc = (short)out[1];
    return;

main_path:
    obj = self->owner;
    five = 5;
    self->f14 = (short)-(obj->field200 >> 8);
    self->f16 = (short)((obj->field204 >> 4) - 0x32);
    self->f18 = (short)(obj->field208 >> 8);
    self->f1e = (short)(self->f1e + self->f06);

    switch (self->f04) {
    case 0:
        if (self->f06 == 0) {
            self->owner->field236 = 1;
            self->owner->field230 = 0x1000;
            self->owner->field234 = 0x1000;
            fn_42e740((int)g_00a37cc8, 0x2666, 0, (int)self->owner);
            if ((self->owner->flags250 & 0x200000u) != 0) {
                fn_410ff0(self->owner, 0);
                self->owner->field204 = self->owner->field204 - 0x64;
                self->f16 = (short)(self->owner->field204 - 0x32);
            }
        }
        v = self->f44;
        self->f06 = (short)(self->f06 + 4);
        if (v <= 0xf7f7f7) {
            v += 0x80808;
            self->f44 = v;
        }
        if (self->f2c <= 0x12c) {
            self->f2c = (short)(self->f2c + 0x10);
        } else if (self->f2e <= 0xc8) {
            self->f2e = (short)(self->f2e + 0x10);
            self->f30 = (short)(self->f30 + 0x10);
        } else {
            self->f04 = 1;
        }
        break;

    case 1:
        if (self->f38 < 5) {
            self->f38++;
        }
        if (self->f38 == 4) {
            fn_42e5f0(0, (int)g_00a37cc8);
            fn_42e740((int)g_00a37cca, 0x2666, 0, (int)self->owner);
        }
        if (self->f38 == 5) {
            short t = self->owner->field230;
            if (t > 0) {
                self->owner->field230 = (short)(t - 0x19a);
                self->owner->field234 = (short)(self->owner->field234 - 0x19a);
            } else if (self->f2e > 0x18) {
                self->f2e = (short)(self->f2e - 0x14);
                self->f30 = (short)(self->f30 - 0x14);
            } else {
                self->f2e = 4;
                self->f30 = 4;
                if (self->f2c > 0x24) {
                    self->f2c = (short)(self->f2c - 0x20);
                } else {
                    self->f2c = 4;
                    self->f04 = 2;
                }
                self->owner->flags24c |= 0x10u;
            }
        }
        break;

    case 2:
        if (self->owner->id2f2 == 0x0e || self->owner->id2f2 == 0x07 ||
            self->owner->id2f2 == 0x08) {
            self->owner->flags248 |= 0x12080000u;
            self->code = 0;
            self->owner->field236 = 0;
            return;
        }
        self->f38++;
        if (self->f38 != 0x19) {
            return;
        }
        self->f04 = 3;
        if (self->f3e != 0) {
            v = self->f3e;
        } else {
            v = g_00a2fa00[self->owner->field2bc].field8 & 0xfff;
        }
        fn_40ca20(self->owner, v);
        fn_4412f0(self->owner, self->owner->field200 >> 8,
                  self->owner->field208 >> 8, out);
        self->owner->field2bc = (short)out[1];
        if ((self->owner->flags248 & 1u) != 0) {
            fn_44cf90(self->owner);
        }
        return;

    case 3:
        if (self->f38 < 0x2d) {
            self->f38++;
        }
        if (self->f38 == 0x2c) {
            fn_42e740((int)g_00a37cca, 0x2666, 0, (int)self->owner);
            i = 0;
            if (g_004c651c > 0) {
                do {
                    obj = g_00a2d660[i];
                    if (obj != self->owner) {
                        dx = (obj->field200 >> 8) + (int)self->f14;
                        dz = (obj->field208 >> 8) - (int)self->f18;
                        if (dx * dx + dz * dz < 0x57e4) {
                            fn_42f560(obj, 0x12, 0x80000);
                            obj = g_00a2d660[i];
                            fn_42e740((int)g_00a37cd4, 0x2666, 0, (int)obj);
                        }
                    }
                    i++;
                } while (i < g_004c651c);
            }
        }
        if (self->f38 != 0x2d) {
            break;
        }
        if (self->f2c <= 0x12c) {
            self->f2c = (short)(self->f2c + 0x20);
        } else if (self->f2e <= 0xc8) {
            self->f2e = (short)(self->f2e + 0x14);
            self->f30 = (short)(self->f30 + 0x14);
        } else {
            self->owner->flags24c &= ~0x10u;
            if (self->owner->field230 < 0x1000) {
                self->owner->field230 = (short)(self->owner->field230 + 0x19a);
                self->owner->field234 = (short)(self->owner->field234 + 0x19a);
            } else {
                fn_42e740((int)g_00a37cc8, 0x2666, 0, (int)self->owner);
                self->f04 = 4;
            }
        }
        break;

    case 4:
        self->f38++;
        if (self->f38 == 0x32) {
            self->f04 = five;
        }
        break;

    case 5:
        self->f06 = (short)(self->f06 - 4);
        if (self->f2e >= 0x14) {
            self->f2e = (short)(self->f2e - 0x10);
            self->f30 = (short)(self->f30 - 0x10);
        } else {
            if (self->f44 != 0) {
                self->f44 = self->f44 - 0x80808;
            }
            self->f2e = 4;
            self->f30 = 4;
            if (self->f2c >= 0x14) {
                self->f2c = (short)(self->f2c - 0x10);
            } else {
                self->code = 0;
                self->owner->field236 = 0;
                self->owner->flags24c &= ~0x20000u;
                fn_42e5f0(0, (int)g_00a37cc8);
                return;
            }
        }
        break;
    }

    if ((self->owner->flags248 & 0x40000u) != 0) {
        fn_425720(self, g_00a2d7ec, self->f44, 0);
        self->f1e = (short)(self->f1e + 0x200);
        fn_425720(self, g_00a2d7ec, self->f44, 0);
        self->f1e = (short)(self->f1e - 0x200);
    }
}
