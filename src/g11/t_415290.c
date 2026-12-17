/* PORT NOTES:
 * Target: PC.EXE VA 0x00415290..0x00415b18 (2185 B code / 2192 B span)
 * Region: GAME / TU 11. Compiler: MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 * Signature: int __fastcall t_415290(Obj415290 *self [ecx], int flags [edx])
 * Object update/activation dispatcher. Active path runs while flags2c bit 2
 * is clear; otherwise the deactivation path runs. Returns 1 when the update
 * completed, 0 on early-out.
 */

typedef struct Desc415290 {
    int f00;                    /* 0x00 */
    int f04;                    /* 0x04 */
    unsigned char pad08[4];     /* 0x08 */
    unsigned char f0c;          /* 0x0c */
    unsigned char pad0d[2];     /* 0x0d */
    unsigned char f0f;          /* 0x0f */
    unsigned char f10;          /* 0x10 */
    unsigned char f11;          /* 0x11 */
    unsigned char f12;          /* 0x12 */
    unsigned char f13;          /* 0x13 */
    unsigned char f14;          /* 0x14 */
    unsigned char f15;          /* 0x15 */
    unsigned char f16;          /* 0x16 */
    unsigned char pad17;        /* 0x17 */
    unsigned char f18;          /* 0x18 */
    unsigned char f19;          /* 0x19 */
    unsigned char f1a;          /* 0x1a */
    unsigned char f1b;          /* 0x1b */
    short f1c;                  /* 0x1c */
    short f1e;                  /* 0x1e */
    short f20;                  /* 0x20 */
    short f22;                  /* 0x22 */
    short f24;                  /* 0x24 */
    short f26;                  /* 0x26 */
    unsigned char pad28[2];     /* 0x28 */
    short f2a;                  /* 0x2a */
    unsigned char pad2c[4];     /* 0x2c */
    short f30;                  /* 0x30 */
} Desc415290;

typedef struct Obj415290 {
    Desc415290 *desc;           /* 0x00 */
    int f04;                    /* 0x04 */
    unsigned char pad08[4];     /* 0x08 */
    short f0c;                  /* 0x0c */
    short f0e;                  /* 0x0e */
    short f10;                  /* 0x10 */
    unsigned char pad12[4];     /* 0x12 */
    short f16;                  /* 0x16 */
    unsigned char pad18[6];     /* 0x18 */
    short f1e;                  /* 0x1e */
    int f20;                    /* 0x20 */
    unsigned int flags24;       /* 0x24 */
    unsigned int flags28;       /* 0x28 */
    unsigned char flags2c;      /* 0x2c */
    unsigned char f2d;          /* 0x2d */
    unsigned char pad2e[2];     /* 0x2e */
    unsigned char f30;          /* 0x30 */
    unsigned char pad31;        /* 0x31 */
    unsigned short f32;         /* 0x32 */
} Obj415290;

typedef struct TableEntry415290 {
    unsigned char pad0[0x248];  /* 0x00 */
    unsigned int f248;          /* 0x248 */
} TableEntry415290;

typedef struct AnimInfo415290 {
    unsigned int field0;        /* 0x00 */
    unsigned char pad04[0x20];
} AnimInfo415290;

typedef struct Unk445950 {
    unsigned char pad00[0x74];  /* 0x00 */
    unsigned short f74;         /* 0x74 */
    unsigned char pad76[4];     /* 0x76 */
    unsigned short f7a;         /* 0x7a */
} Unk445950;

extern int g_004c6538;
extern int g_004c654c;
extern int g_004c6550;
extern int g_004c6554;
extern short g_004c6558;
extern int g_004c6560;
extern short g_00a5f642;
extern short g_00a37c40;
extern short g_00a37d26[];
extern AnimInfo415290 *g_00a2fa00;
extern TableEntry415290 *g_00a30b58[];
extern Obj415290 *g_00a312e4[];

extern void __fastcall fn_414a30(Obj415290 *o);
extern void __fastcall fn_414a70(Obj415290 *self);
extern void __fastcall fn_414ad0(void *src, void *dst);
extern void __fastcall fn_414b50(void *a, void *b);
extern int __fastcall fn_414b70(Obj415290 *obj);
extern int __fastcall fn_414bf0(Obj415290 *self, int item, unsigned int arg);
extern void __fastcall fn_414d40(Obj415290 *self, unsigned int argb, unsigned int argc);
extern void __fastcall fn_414e50(Obj415290 *obj, int param2, int param3, int param4, int param5);
extern void __fastcall fn_414fa0(int owner, int idx, int state);
extern void __fastcall fn_415040(Obj415290 *self, int flag);
extern void __fastcall fn_415120(Obj415290 *self);
extern void __fastcall fn_415170(Obj415290 *self);
extern void __fastcall fn_415e50(Obj415290 *self);
extern void __fastcall fn_415f50(Obj415290 *self);
extern void __fastcall fn_417cf0(Obj415290 *self, int a, int b);
extern void __fastcall fn_418ae0(void *obj, int flags, int extra);
extern void *__fastcall fn_424b60(void *obj, int type, int a, int b);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_42f560(int self, int v, unsigned int mask);
extern int __fastcall fn_4357a0(Obj415290 *self);
extern void *__fastcall fn_445950(unsigned short key);
extern void __fastcall fn_4488a0(Obj415290 *self);
extern void __fastcall fn_448920(Obj415290 *self, int param);
extern int __fastcall fn_449170(void *p);
extern void __fastcall fn_44d600(int id);
extern void __fastcall fn_44d650(void *obj);
extern int __fastcall fn_458320(unsigned short key);

int __fastcall t_415290(Obj415290 *self, int flags)
{
    int m;
    int t;
    int f4;
    short pos[3];

    if (self->desc == 0 || !(self->flags2c & 1))
        return 0;

    g_00a5f642 = 1000;

    m = self->flags28 & 1;
    if (m && (self->flags28 & 2)) {
        self->flags2c &= 0xe3;
        flags |= 4;
    }

    t = self->flags28 & 0x10000;
    if (t && (self->flags28 & 0x20000)) {
        self->flags2c &= 0xe3;
        return 0;
    }

    if (!(self->flags2c & 4)) {
        /* ---------- active object ---------- */
        if ((flags & 2) && !(self->flags28 & 0x100) && g_004c6560) {
            if (fn_414b70(self))
                return 0;
        }

        fn_414fa0((int)self, self->desc->f0f, self->desc->f12);

        if (self->flags24 & 0x80000000u) {
            if (fn_414bf0(self, self->desc->f1a, 0x10000))
                return 0;

            if (!(self->flags24 & 0x80000)) {
                short s = self->desc->f20;
                if (s) {
                    Obj415290 *o = g_00a312e4[s];
                    if (o && !(o->flags2c & 4)) {
                        fn_415170(self);
                        return 0;
                    }
                }
            }
            if (!(self->flags24 & 0x20000)) {
                short s = self->desc->f24;
                if (s) {
                    Obj415290 *o = g_00a312e4[s];
                    if (o && !(o->flags2c & 4)) {
                        fn_415170(self);
                        return 0;
                    }
                }
            }
        }

        f4 = flags & 4;
        if (f4) {
            self->flags2c |= 4;
            fn_415120(self);
        }

        fn_414d40(self, flags, 0);

        self->desc->f30 = 0;
        self->desc->f19 = 0;
        g_004c654c = g_004c6554;
        g_004c6550 = g_004c6554;

        if (self->f2d)
            fn_44d600(self->f32);

        if (self->desc->f14) {
            TableEntry415290 *te = g_00a30b58[self->desc->f14];
            if (te && !(te->f248 & 0x12080000) && fn_449170(te))
                fn_44d650(te);
        }

        if (self->desc->f00) {
            if (self->flags28 & 4)
                fn_417cf0(self, g_00a37c40, (self->flags28 >> 14) & 1);
            fn_414b50(self, self->desc->f00);
            if ((self->flags2c |= ((Obj415290 *)self->desc->f00)->flags2c & 2) & 2)
                fn_4357a0(self);
        }

        if (self->f30 != 0x86)
            self->desc->f18 = 1;

        if (f4 && (self->flags24 & 0x20000)) {
            Obj415290 *o = g_00a312e4[self->desc->f24];
            if (o && o != self) {
                fn_414ad0(self, o);
                fn_418ae0(o, flags | 0x21, 0);
            }
        }

        if (self->flags24 & 0x80000) {
            Unk445950 *u = fn_445950(self->desc->f20);
            if (u) {
                u->f74 = self->f1e;
                u->f7a ^= 1;
            } else if (fn_458320(self->desc->f20) == 0) {
                if (!(g_00a2fa00[self->desc->f20].field0 & 0x8000))
                    fn_418ae0((void *)(int)self->desc->f20, 0x81, 1000);
            }
        }

        fn_414e50(self, 0x200, 0x200000, self->desc->f1c, self->desc->f1e);

        {
            self->flags28 &= 0xffdfffff;
            if (self->flags28 & 0x400000)
                self->flags28 |= 0x200000;
        }

        {
            short gv = g_004c6558;
            if ((gv == 4 && (self->f1e == 0x68 || self->f1e == 0xb2)) ||
                (gv == 0xe && (self->f1e == 0x10e || self->f1e == 0x10f))) {
                if (self->f30 == 0xff)
                    fn_414a70(self);
                else
                    fn_414a30(self);
            }
        }

        if (!(flags & 8)) {
            fn_415e50(self);
            if (self->flags24 & 0x80) {
                fn_415f50(self);
            } else if (self->flags24 & 0x400000) {
                self->flags2c &= 0xfe;
                if ((flags & 1) && self->desc->f00 == 0 &&
                    (self->flags28 & 4) && self->f04) {
                    fn_424b60(self, 0x2b, 0, 0);
                    fn_417cf0(self, g_00a37c40, ((self->flags28 >> 14) & 1) + 2);
                }
            }
        }

        if (self->flags24 & 0x40) {
            if (self->desc->f12 == 3) {
                unsigned char c = self->desc->f0c;
                if (c != 3 && c != 0x21)
                    self->f16 = self->desc->f2a;
                fn_448920(self, g_004c6538);
            }
        }

        fn_415170(self);
        return 1;
    }

    /* ---------- inactive object ---------- */
    if (m)
        return 0;

    if (t) {
        self->flags2c &= 0xfb;
        fn_415040(self, 0);
        return 0;
    }

    if (!(self->flags2c & 8)) {
        /* not flagged for deactivation */
        if ((flags & 2) && (self->flags28 & 0x100) &&
            (self->flags28 & 0xf0) != 0xf0 && g_004c6560) {
            if (fn_414b70(self))
                return 0;
        }

        if (self->flags24 & 0x80000000u) {
            if (fn_414bf0(self, self->desc->f1b, 0x20000))
                return 0;

            if (!(self->flags24 & 0x100000)) {
                short s = self->desc->f22;
                if (s) {
                    Obj415290 *o = g_00a312e4[s];
                    if (o && !(o->flags2c & 4))
                        return 0;
                }
            }
            if (!(self->flags24 & 0x40000)) {
                short s = self->desc->f26;
                if (s) {
                    Obj415290 *o = g_00a312e4[s];
                    if (o && !(o->flags2c & 4))
                        return 0;
                }
            }
        }

        self->flags2c |= 8;
        fn_414d40(self, flags, 1);

        self->desc->f30 = 0;
        g_004c654c = g_004c6554;

        if (self->f2d)
            fn_44d600(self->f32);

        fn_414fa0((int)self, self->desc->f10, self->desc->f13);

        if (self->desc->f15) {
            TableEntry415290 *te = g_00a30b58[self->desc->f15];
            if (te && !(te->f248 & 0x12080000) && fn_449170(te))
                fn_44d650(te);
        }

        if (self->desc->f04) {
            if (self->flags28 & 8)
                fn_417cf0(self, g_00a37c40, (self->flags28 >> 15) & 1);
            fn_414b50(self, self->desc->f04);
            if ((self->flags2c |= ((Obj415290 *)self->desc->f04)->flags2c & 2) & 2)
                fn_4357a0(self);
        }

        if (self->f30 != 0x86)
            self->desc->f18 = 1;

        if (self->flags24 & 0x40000) {
            Obj415290 *o = g_00a312e4[self->desc->f26];
            if (o && o != self) {
                fn_414ad0(self, o);
                fn_418ae0(o, flags | 0x21, 0);
            }
        }

        if (self->flags24 & 0x100000) {
            Unk445950 *u = fn_445950(self->desc->f22);
            if (u) {
                u->f74 = self->f1e;
                u->f7a ^= 1;
            } else if (fn_458320(self->desc->f22) == 0) {
                if (!(g_00a2fa00[self->desc->f22].field0 & 0x8000))
                    fn_418ae0((void *)(int)self->desc->f22, 0x81, 1000);
            }
        }

        fn_414e50(self, 0x400, 0x800000, self->desc->f1e, self->desc->f1c);

        {
            self->flags28 &= 0xffdfffff;
            if (self->flags28 & 0x800000)
                self->flags28 |= 0x200000;
        }

        if (!(flags & 8)) {
            if (self->f30 == 0x86) {
                pos[0] = -self->f0c;
                pos[1] = self->f0e;
                pos[2] = self->f10;
                fn_424b60(pos, 0x25, self->f20, 0);
                fn_424b60(pos, 0x24, self->f20, 0);
                if (self->desc->f18 >= self->desc->f16)
                    fn_42f560(g_004c6560, 0x12, 0x100000);
            }

            fn_415e50(self);
            if (self->flags24 & 0x100) {
                fn_415f50(self);
            } else if (self->flags24 & 0x1000000) {
                self->flags2c &= 0xfe;
                if ((flags & 1) && self->desc->f04 == 0 && self->f04) {
                    fn_424b60(self, 0x2b, 0, 0);
                    fn_417cf0(self, g_00a37c40, ((self->flags28 >> 15) & 1) + 2);
                }
            }
        }

        if (self->flags24 & 0x40) {
            if (self->desc->f13 == 3)
                fn_448920(self, g_004c6538);
            if (self->desc->f13 == 0x21) {
                fn_4488a0(self);
                return 1;
            }
        }

        return 1;
    }

    /* flagged: start/stop the deactivation sequence */
    if (self->flags28 & 2)
        return 0;
    if (self->flags28 & 0x20000) {
        self->flags2c &= 0xf7;
        fn_415040(self, 1);
        return 0;
    }
    if (self->flags2c & 0x10)
        return 0;

    fn_415e50(self);
    self->flags2c |= 0x10;
    self->flags28 &= 0xffdfffff;

    if (self->desc->f11)
        fn_42e740(g_00a37d26[self->desc->f11], 0x2666, 1, (int)self);

    if (!(self->flags28 & 0x2000000)) {
        if (!(self->flags24 & 0x1000) && (flags & 1) && self->f04) {
            if (self->flags24 & 0x30) {
                fn_424b60(self, 0x2b, 0, 0);
                fn_417cf0(self, g_00a37c40, ((self->flags28 >> 15) & 1) + 2);
            } else {
                fn_417cf0(self, g_00a37c40, (self->flags28 >> 15) & 1);
            }
        }

        self->flags2c &= 0xfe;
        fn_414a70(self);
    }
    return 1;
}
