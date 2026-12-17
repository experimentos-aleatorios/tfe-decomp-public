/*
 * src/g13/t_4291d0.c -- Clean C reconstruction of 0x004291d0 (TU 13, GAME).
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004291d0..0x00429480 (678 B code / 688 B span, 16 relocs).
 * - Semantics: animates a world particle/effect object (UV pulse/toggle via fn_425830,
 *   sprite draw via fn_425720, optional link update via fn_44dca0, lifetime decay with
 *   grayscale fade-out for n < 8 or RGB brighten for n >= 8, and collision rollback
 *   via fn_441530).
 * - AnimEntry stride is 0x48 bytes (target uses f40 * 72 addressing).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Node {
    unsigned char pad0[0x24c];
    unsigned int field_24c;
} Node;

typedef struct SubObj2 {
    unsigned char pad0[0x38];
    void *field_38;
} SubObj2;

typedef struct SubObj1 {
    unsigned char pad0[0x04];
    SubObj2 *field_04;
} SubObj1;

typedef struct WorldObj {
    short code;                 /* 0x00 */
    short pad02;                /* 0x02 */
    short x;                    /* 0x04 */
    short y;                    /* 0x06 */
    Node *owner;                /* 0x08 */
    unsigned char pad0c[0x04];
    SubObj1 *f10;               /* 0x10 */
    short f14;                  /* 0x14 */
    short f16;                  /* 0x16 */
    short f18;                  /* 0x18 */
    short link;                 /* 0x1a */
    short f1c;                  /* 0x1c */
    short f1e;                  /* 0x1e */
    short f20;                  /* 0x20 */
    short pad22;                /* 0x22 */
    short f24;                  /* 0x24 */
    short f26;                  /* 0x26 */
    short f28;                  /* 0x28 */
    short pad2a;                /* 0x2a */
    short f2c;                  /* 0x2c */
    short f2e;                  /* 0x2e */
    short f30;                  /* 0x30 */
    unsigned char pad32[0x06];
    short f38;                  /* 0x38 */
    short pad3a;                /* 0x3a */
    short f3c;                  /* 0x3c */
    short f3e;                  /* 0x3e */
    int f40;                    /* 0x40 */
    int f44;                    /* 0x44 */
} WorldObj;

typedef struct AnimNode {
    unsigned char pad0[0x24];
    unsigned char flags24;      /* 0x24 */
} AnimNode;

typedef struct AnimEntry {
    short field_00;             /* 0x00 */
    short pad02;
    unsigned char pad04[0x04];
    Node *field_08;             /* 0x08 */
    AnimNode *field_0c;         /* 0x0c */
    unsigned char pad10[0x2c];
    short field_3c;             /* 0x3c */
    short pad3e;
    unsigned char pad40[0x08];
} AnimEntry;

extern AnimEntry *g_00a366ac;
extern short g_00a5c66a;
extern int g_00a2d7ec;
extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;

extern void __fastcall fn_425830(void *obj, short b, short a1, short a2, short a3, short flag);
extern void __fastcall fn_425720(WorldObj *self, int a2, int a3, int a4);
extern int __fastcall fn_44dca0(int a, int b, int arg0, short arg1);
extern int __fastcall fn_441530(int a);

void __fastcall t_4291d0(WorldObj *self)
{
    AnimEntry *ent;
    AnimNode *an;
    short bp;
    short n;
    int saved;
    int color;
    int q;
    unsigned char al;
    unsigned char dl;

    ent = &g_00a366ac[self->f40];
    bp = self->x;

    q = bp / 4;
    al = (unsigned char)(((q + 1) * 0xe0) & 0x60);
    dl = (unsigned char)(((0x18 - (q << 3)) & 0x20) + 0x40);

    self->f38 ^= 1;
    if (self->f38 != 0) {
        bp++;
        self->x = bp;
    }

    fn_425830(self->f10->field_04->field_38, al, dl, 0x1f, 0x1f, self->f38);

    self->f1c = 0;
    self->f1e = (short)(0x400 - g_00a5c66a);
    self->f20 = 0x0c00;
    fn_425720(self, g_00a2d7ec, self->f44, 0);

    saved = (int)ent->field_08;
    an = ent->field_0c;
    if (self->y & 1) {
        fn_44dca0((int)ent->field_08, (int)an, (int)self, self->f2c >> 4);
    }

    self->f3e = (short)(self->f3e - 1);
    if (an != 0 && (an->flags24 & 4) == 0) {
        self->f3e = 0;
    }

    n = self->f3e;
    if (n == 0) {
        self->code = n;
        ent->field_3c = (short)(ent->field_3c - 1);
        if (ent->field_3c != n) {
            return;
        }
        ent->field_00 = n;
        if (saved == 0) {
            return;
        }
        ((Node *)ent->field_08)->field_24c &= 0x7fffffff;
        return;
    }

    if (n < 8) {
        short d;
        int tmp;
        int r2;
        unsigned char r1;
        int r3;

        d = (16 - n) * 10;
        self->f30 = (short)(self->f30 + d);
        self->f2e = (short)(self->f2e + d);
        self->f2c = (short)(self->f2c + d);

        color = self->f44;
        r2 = (color & 0xf0) * 2;
        r1 = (color >> 8) & 0xf0;
        r3 = (color >> 16) & 0xf0;
        tmp = (r1 + r2 + r3) >> 2;
        if (tmp != 0) {
            tmp -= 16;
        }
        self->f44 = ((tmp << 16) | (tmp << 8)) | tmp;
        self->f28 = (short)((16 - self->f3e) * self->f28 / 16);
        self->f24 = (short)((16 - self->f3e) * self->f24 / 16);
        self->f26 += -4;
    } else {
        int r;
        int g;
        int b;

        self->f30 = (short)(self->f30 + 0x56);
        self->f2e = (short)(self->f2e + 0x56);
        self->f2c = (short)(self->f2c + 0x56);

        color = self->f44;
        r = color & 0xff;
        g = (color >> 8) & 0xff;
        b = (color >> 16) & 0xff;
        r += 0x0c;
        g += 0x0c;
        b += 0x0c;
        if (r > 0xff) {
            r = 0xff;
        }
        if (g > 0xff) {
            g = 0xff00;
        } else {
            g = g << 8;
        }
        if (b > 0xff) {
            b = 0xff0000;
        } else {
            b = b << 16;
        }
        self->f44 = b | g | r;
    }

    g_00a2d880 = self->f14;
    g_00a2d884 = self->f16;
    g_00a2d888 = self->f18;
    self->f18 = (short)(self->f18 + self->f28);
    self->f16 = (short)(self->f16 + self->f26);
    self->f14 = (short)(self->f14 + self->f24);

    if (saved != 0) {
        g_00a2d890 = self->f14;
        g_00a2d894 = self->f16;
        g_00a2d898 = self->f18;
        if (fn_441530(8) != 0) {
            self->f14 = (short)g_00a2d880;
            self->f16 = (short)g_00a2d884;
            self->f18 = (short)g_00a2d888;
        }
    }
}
