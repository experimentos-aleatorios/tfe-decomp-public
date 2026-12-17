#include <stdlib.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00430790..0x00431150 (2496 B span, TU 15, GAME)
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0
 * ABI: __fastcall (ecx = self, edx = arg2) + 3 stack args, ret 0xc.
 * Semantics: resolves a hit against an actor -- picks a damage figure from the
 * actor state, computes the angle to the attacker, scales the damage by the
 * weapon/state flags, applies it through t_4305e0 and updates the actor's
 * hit-reaction state fields.
 */
typedef struct SubObj {
    unsigned char pad00[0x34];
    unsigned char f34;
    unsigned char pad35[0x51 - 0x35];
    unsigned char f51;
} SubObj;

typedef struct HitObj {
    unsigned char pad00[0x2e];
    short f2e;
} HitObj;

typedef struct Arg20 {
    HitObj *obj;
    unsigned char pad04[0x0c - 0x04];
    short f0c;
    short pad0e;
    short f10;
} Arg20;

typedef struct Table16 {
    short val;
    unsigned char pad[14];
} Table16;

typedef struct Obj {
    unsigned char pad00[0x2c];
    SubObj *sub;
    unsigned char pad30[0x200 - 0x30];
    int f200;
    unsigned char pad204[4];
    int f208;
    unsigned char pad20c[0x230 - 0x20c];
    short f230;
    short f232;
    short f234;
    short f236;
    unsigned char pad238[0x248 - 0x238];
    unsigned int f248;
    unsigned int f24c;
    unsigned int f250;
    unsigned char pad254[0x28c - 0x254];
    int f28c;
    unsigned char pad290[0x294 - 0x290];
    unsigned int f294;
    unsigned char pad298[0x2c0 - 0x298];
    short f2c0;
    short f2c2;
    unsigned char pad2c4[0x2d6 - 0x2c4];
    short f2d6;
    short f2d8;
    unsigned char pad2da[0x2e8 - 0x2da];
    unsigned short f2e8;
    unsigned char pad2ea[0x2f1 - 0x2ea];
    unsigned char f2f1;
    unsigned char f2f2;
    unsigned char f2f3;
    unsigned char pad2f4[1];
    unsigned char f2f5;
    unsigned char pad2f6[0x305 - 0x2f6];
    unsigned char f305;
    unsigned char f306;
    unsigned char pad307[1];
    unsigned char f308;
    unsigned char f309;
} Obj;

extern unsigned int *g_004b5c58;
extern int g_004c6538;
extern Table16 g_00a362d4[];
extern short g_00a68fc2;
extern short g_00a37c44[];

extern int __fastcall fn_410c40(Obj *self);
extern int __fastcall fn_418d80(void);
extern int __fastcall fn_418dd0(void);
extern short __fastcall fn_41ad00(Obj *owner);
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_424b60(void *obj, int type, int a, int b);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern int __fastcall fn_42f060(Obj *a, Obj *b);
extern void __fastcall fn_42f560(Obj *self, int v, unsigned int mask);
extern void __fastcall fn_42f760(Obj *o, unsigned int x);
extern void __fastcall fn_430580(Obj *obj);
extern void __fastcall fn_4305e0(Obj *p, int d);
extern int __fastcall fn_430630(void *obj, int amount);
extern int __fastcall fn_4306e0(Obj *a, Obj *b, int off, int *out);
extern unsigned char __fastcall fn_430720(Obj *p);
extern char __fastcall fn_4352c0(void);
extern int __fastcall fn_435350(void);
extern void __fastcall fn_4353c0(void);
extern void __fastcall fn_44d650(Obj *obj);

int __fastcall t_430790(Obj *self, Obj *arg2, Arg20 *arg20, int arg24, Obj *arg28)
{
    int damage;
    int local18;
    int ebpVal; unsigned int mask18 = ~0x18u;

    local18 = 0;
    if (self == 0) return 0;
    if (self->f248 & 0x20000000u) return 0;
    if (self->f24c & 0x20000000u) return 0;
    if (self->f2f2 == 0x28) return 0;
    if (self->f305 == 0x12) return 0;

    if (!(self->f248 & 1u)) {
        if (self->sub->f51 != 0) {
            if (fn_4352c0() != 0) {
                self->f2e8 |= 0x80;
                self->f309 = 0x51;
            } else {
                local18 = fn_435350() & 0xff;
                if (local18 != 0 && local18 > fn_4201e0(8)) {
                    self->f2e8 |= 0x80;
                    self->f309 = 0x51;
                }
            }
        }
        if (self->f309 != 0x51)
            self->f2e8 &= 0xff7f;
    }

    if (arg2 != 0) {
        int v;
        if (arg24 != 1 && arg24 != 3 && arg24 != 2 && arg24 != 4) {
            switch (self->f2f2) {
            case 0x11: v = 10; break;
            case 0x14:
            case 0x15: v = 10; break;
            case 0x1e: v = 10; break;
            case 0x26: v = 10; break;
            case 0x24: v = 11; break;
            default: v = (fn_418dd0() & 3) + 6; break;
            }
        } else {
            switch (self->f2f2) {
            case 0x11: v = 2; break;
            case 0x14: v = 4; break;
            case 0x15: v = 5; break;
            case 0x1e: v = 2; break;
            case 0x24: v = 4; break;
            case 0x26: v = 5; break;
            default: v = abs(fn_418dd0()) & 1; break;
            }
        }
        fn_42e740(g_00a37c44[v], 0x2666, 0, (int)self);
        arg2->f24c = arg2->f24c & ~2u;
        ebpVal = fn_41ad00(arg2);
        ebpVal = abs(ebpVal - fn_41ad00(self));
    } else {
        if (arg20 != 0 && arg20->obj != 0 && arg20->obj->f2e != 0) {
            short a;
            short dxw;
            short bpw;
            short ediTmp;
            short c;
            ediTmp = fn_41ad00(self);
            a = (short)(fn_41ae90((self->f200 >> 8) - arg20->f0c,
                                 (self->f208 >> 8) - arg20->f10) << 4);
            c = arg20->obj->f2e;
            dxw = (short)(c - 0x4000);
            bpw = (short)(c + 0x4000);
            if (a >= dxw && a <= bpw) {
                ediTmp -= 0x8000;
            } else if (dxw > bpw && (a >= dxw || a <= bpw)) {
                ediTmp -= 0x8000;
            }
            ebpVal = (short)(ediTmp - c);
        } else {
            ebpVal = (short)fn_41ad00(self);
        }
    }

    damage = fn_4306e0(self, arg2, arg24, &local18);
    if (arg24 == 0x22)
        damage += damage;

    if (self->f248 & 1u) {
        fn_4353c0();
        if (((arg24 == 1 || arg24 == 3 || arg24 == 2 || arg24 == 4) && fn_430720(arg2) != 0) || arg24 == 0x23) {
            fn_4305e0(self, fn_430630(arg28, damage));
        } else {
            if (!(self->f2e8 & 0x80u)) goto full;
            goto half;
        }
    } else {
        fn_44d650(self);
        if (arg24 != 1 && arg24 != 3 && arg24 != 2 && arg24 != 4) {
            if (arg24 == 0x23) goto tailc;
            if (arg24 == 0x22) goto mid;
            {
                unsigned int gv = *g_004b5c58;
                if (gv & 0x800000u) {
                    if (self->f2e8 & 0x80u) { half: fn_4305e0(self, damage / 8); }
                    else { full: fn_4305e0(self, damage); }
                } else if (self->f2e8 & 0x80u) {
                    fn_4305e0(self, damage / 4);
                } else {
                    fn_4305e0(self, damage * 2);
                }
            }
            goto after;
        }
    mid:
        if (arg24 != 0x23 && arg24 != 0x22) {
            fn_424b60(0, 0x17, 0, self->f2f3);
            switch (g_00a68fc2) {
            case 1:
                damage += 10;
                break;
            case 2:
                damage += 5;
                break;
            case 3: {
                int dist = fn_42f060(self, arg2);
                if (dist < 0x15f90) {
                    damage += 0x200;
                } else {
                    int q = 0xC800 / fn_41ae40(dist);
                    damage = damage + q + q * 2;
                }
                break;
                }
            }
        }
    tailc:
        {
            unsigned int gv = *g_004b5c58;
            if (!(gv & 0x800000u)) {
                if (!(gv & 0x2000000u)) damage *= 4;
                else damage += damage;
            }
        }
        fn_4305e0(self, damage);
        {
            if (self->f2f2 == 0x0e || self->f2f2 == 0x07 || self->f2f2 == 0x08 ||
                self->f2f2 == 0x06 || self->f2f2 == 0x13) {
                int thr = (short)g_00a362d4[self->f2f2].val / 4;
                int cur = (short)self->f2c2;
                if (cur > thr) {
                    if (cur - damage < thr)
                        fn_424b60(0, 0x10, 0, self->f2f3);
                    else
                        fn_424b60(arg28, 0x0e, 0xc0, self->f2f3);
                }
            }
        }
    }

after:
    if ((short)self->f2c2 <= 0) {
        self->f2c2 = 0;
        if (self->f248 & 1u) {
            fn_42f560(self, 0x12, 0x100000);
            return damage;
        }
        if (arg2 != 0) {
            self->f24c |= 0x4000u;
            self->f2d6 = (short)(fn_41ae90((self->f200 - arg2->f200) >> 8,
                                           (self->f208 - arg2->f208) >> 8) << 4);
            self->f2d8 = 0x40;
        }
        fn_42f560(self, 0x12, 0x80000);
        return damage;
    }

    if (arg24 == 0x20)
        return damage;

    if (arg2 != 0) {
        self->f28c = g_004c6538;
        if (arg24 == 1 || arg24 == 3 || arg24 == 2 || arg24 == 4)
            self->f2f5++;
        else if (arg24 == 0x23)
            self->f2f5 = 0x10;
        else
            self->f2f5 += 2;
    }

    if (arg24 == 1 || arg24 == 3 || arg24 == 2 || arg24 == 4) {
        if (self->f2f1 & 3u) {
            self->f236 = 0;
            self->f309 = 0x35;
        }
        {
            int dx = (self->f200 >> 8) - (arg2->f200 >> 8);
            int dy = (self->f208 >> 8) - (arg2->f208 >> 8);
            if (dx * dx + dy * dy < 0x15f90 && !(self->f248 & 1u))
                self->f309 = 0x34;
        }
        return damage;
    }

    if (self->f309 == 0x52 || self->f309 == 0x3c || self->f309 == 0x3d)
        return damage;

    fn_430580(self);
    {
        unsigned char old305 = self->f305;
        fn_410c40(self);

        if (arg24 == 0x21 && (short)self->f2c0 > 0x32) {
                self->f306 = 0;
                self->f305 = 0;
                self->f294 &= ~8u;
            if (arg20 != 0 && arg20->obj != 0 && arg20->obj->f2e != 0) {
                self->f309 = 0x35;
                self->f236 = 2;
                self->f230 = 0;
                self->f232 = (short)(ebpVal >> 4);
                self->f234 = 0;
            } else if (ebpVal > 0x4000) {
                self->f309 = 0x37;
            } else {
                self->f236 = 0;
                self->f309 = 0x35;
            }
            self->f294 &= ~0x1800u;
            self->f248 &= ~0x20u;
            return damage;
        }

        if (self->f250 & 0x1000000u)
            return damage;

        if (self->f248 & 1u) {
            self->f24c &= 0x7FBFFFFFu;
            if (self->f2f5 >= 0x10) {
                self->f2f5 = 0;
                if ((short)self->f2c0 > 0x32) {
                    fn_42f760(self, 0x10);
                    return damage;
                }
                    self->f308 = 0;
                    self->f309 = 0x55;
                    self->f306 = self->f305;
                    self->f294 &= 0xFFFFE7E7u;
                    self->f248 &= ~0x20u;
                return damage;
            }
            if (!(self->f2e8 & 0x80u)) {
                if ((short)self->f2c0 <= 0x32) {
                    self->f308 = 0;
                    self->f309 = 0x55;
                    self->f306 = self->f305;
                    self->f294 &= mask18;
                } else {
                    if (arg2 != 0) {
                        ebpVal >>= 4;
                        if (ebpVal >= 0x400 && ebpVal <= 0xc00) {
                            self->f236 = 0;
                            self->f309 = 0x35;
                        } else {
                            self->f309 = 0x37;
                        }
                    } else if (arg20 != 0 && arg20->obj != 0 && arg20->obj->f2e != 0) {
                        ebpVal >>= 4;
                        self->f309 = 0x35;
                        self->f236 = 2;
                        self->f230 = 0;
                        self->f232 = (short)ebpVal;
                        self->f234 = 0;
                    } else if (old305 == 1 || old305 == 5) {
                        self->f236 = 0;
                        self->f309 = 0x35;
                    } else if (old305 == 8 || old305 == 4) {
                        self->f309 = 0x37;
                    } else {
                        self->f236 = 0;
                        self->f309 = 0x35;
                    }
                }
            }
        } else {
            unsigned char f = self->f2f2;
            if (f != 0x11 && f != 0x14 && f != 0x15 && f != 0x16) {
                if (self->f2f5 == 8) {
                    self->f2f5 = 0;
                    fn_42f760(self, 0x10);
                    return damage;
                }
            }
            if (!(self->f2e8 & 0x80u)) {
                if (fn_418d80() & 1) {
                    if (self->sub->f34 != 0) {
                        self->f309 = 0x34;
                    } else {
                        self->f236 = 0;
                        self->f309 = 0x35;
                    }
                } else {
                    self->f236 = 0;
                    self->f309 = 0x35;
                }
            }
        }

        self->f2e8 |= 0x20;
        self->f294 &= mask18;
        if (self->f309 != 0x55)
            self->f305 = 0;
        self->f308 = 0;
        self->f294 &= ~0x1800u;
        self->f248 &= ~0x20u;
        return damage;
    }
}
