/*
 * probes/r_40ada0/cand.c
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040ada0..0x0040b380 (TU 0, GAME).
 * - __fastcall: ecx=self -> esi; edi=changed(short); ebx=4/0x2a; ebp=mask temps.
 * - Shared tail L237 (f30a = 0x2b) is reached from both the main path and the
 *   "mode != 0" handler.
 */

typedef struct Obj4b5c58 {
    short w[0x40];
} Obj4b5c58;

typedef struct Obj4c6560 {
    unsigned char pad[0x2c2];
    short w2c2;
} Obj4c6560;

extern Obj4b5c58 *g_004b5c58;
extern int g_004c64bc;
extern int g_004c64c0;
extern Obj4c6560 *g_004c6560;
extern int g_00a5c7b4;
extern short g_00a68fc2;
extern unsigned char g_00a69008;
extern unsigned char g_00a6900a;
extern unsigned char g_00a6900b;
extern unsigned char g_00a6900c[];
extern int g_00a69284;

typedef struct Ent40ada0 {
    unsigned char pad000[0x248];
    unsigned char f248;
    unsigned char pad249[0x24c - 0x249];
    unsigned int f24c;
    unsigned char pad250[0x294 - 0x250];
    unsigned int f294;
    unsigned int f298;
    unsigned char pad29c[0x2c0 - 0x29c];
    short f2c0;
    unsigned char pad2c2[0x2ec - 0x2c2];
    unsigned char f2ec;
    unsigned char pad2ed[0x2f3 - 0x2ed];
    unsigned char f2f3;
    unsigned char pad2f4[0x304 - 0x2f4];
    unsigned char f304;
    unsigned char f305;
    unsigned char f306;
    unsigned char f307;
    unsigned char f308;
    unsigned char f309;
    unsigned char f30a;
    unsigned char f30b;
} Ent40ada0;

extern int __fastcall fn_40a340(void *self);
extern int __fastcall fn_40a920(void *self);
extern void __fastcall fn_40aca0(void);
extern void __fastcall fn_40bb70(void *self);
extern Ent40ada0 * __fastcall fn_424b60(Ent40ada0 *obj, int type, int a, int b);
extern void __fastcall fn_42f560(void *self, int v, unsigned int mask);
extern void __fastcall fn_432440(void *self, unsigned int v);
extern void __fastcall fn_432530(void *self, unsigned int v);
extern void __fastcall fn_432580(void *self, unsigned int v);
extern void __fastcall fn_4325d0(void *self, int v);
extern int __fastcall fn_448a30(unsigned int v);
extern int __fastcall fn_448d60(unsigned int a, unsigned int b);

int __fastcall t_40ada0(Ent40ada0 *self)
{
    short changed;
    int b;
    unsigned int mask;

    g_004c64c0 = fn_448d60(0, 1);
    changed = 0;
    g_00a69284 = 0;
    if (g_00a5c7b4 & 0x8000) {
        if (fn_448a30(0x28)) {
            g_00a69284 = 1;
        }
    }

    if (fn_40a920(self)) goto Lend;
    if (self->f294 & 0x1000) goto L182;
    if (self->f248 & 0x20) goto L182;
    if (self->f2ec) goto L182;

    if (fn_448a30(0x12)) {
        unsigned char probe;
        probe = self->f305;
        if (probe == 0x14 || probe == 0x15) {
            self->f305 = 0;
            self->f2c0 = 0xc8;
            goto Lend;
        }
        self->f305 = 0x14;
        goto Lend;
    }
    if (fn_448a30(0)) {
        changed = 1;
        self->f305 = 1;
    }
    b = 4;
    if (fn_448a30(7)) {
        changed = 1;
        self->f305 = (unsigned char)b;
    }

    if (self->f2c0 <= 0x32) {
        mask = 0x80400000u;
        if (fn_448a30(3)) {
            if (!(self->f24c & mask)) {
                fn_40bb70(self);
                fn_432440(self, 0x22);
                goto Lend;
            }
        }
        if (fn_448a30(4)) {
            if (!(self->f24c & mask)) {
                fn_40bb70(self);
                fn_432440(self, 0x23);
                goto Lend;
            }
        }
        goto L182;
    }

    if (fn_448a30(3)) {
        changed = 1;
        fn_432440(self, 2);
    }
    if (fn_448a30(4)) {
        changed = 1;
        fn_432440(self, 3);
    }
    if (self->f304 != (unsigned char)b) {
        if (fn_448a30(0xc)) {
            changed = 1;
            fn_432440(self, 9);
        }
    }
    {
        unsigned char probe;
        probe = self->f304;
        if (probe == 2 || probe == 3 || probe == (unsigned char)b || probe == 9) {
            if (!(self->f294 & 0x100)) goto L182;
        }
    }

    if (fn_448a30(8)) {
        self->f305 = 5;
        if (g_00a68fc2 == 0) goto Lend;
        changed = 1;
    }
    if (fn_448a30(0xb)) {
        fn_432530(self, 8);
        changed = 1;
    }
    if (fn_448a30(9)) {
        fn_432440(self, 6);
        changed = 1;
    }
    if (fn_448a30(0xa)) {
        fn_432440(self, 7);
        changed = 1;
    }
    mask = 0x200;
    if (fn_448a30(5)) {
        self->f24c |= mask;
        changed = 1;
        fn_432440(self, 2);
    }
    if (fn_448a30(6)) {
        self->f24c |= mask;
        changed = 1;
        fn_432440(self, 3);
    }
    if (fn_448a30(0xf)) {
        changed = 1;
        self->f305 = 0xc;
    }
    if (fn_448a30(0x10)) {
        changed = 1;
        if (fn_40a340(self)) self->f305 = 0xd;
        else self->f305 = 0xe;
    }

    {
        unsigned char probe;
        short mode;
        probe = self->f309;
        mask = 0x80400000u;
        if (probe != 0x38 && probe != 0x39) {
            if (fn_448a30(0x21)) {
                if (!(self->f24c & mask)) {
                    mode = g_00a68fc2;
                    if (mode == 0) {
                        if (g_00a69008 == 0) goto L114;
                    }
                    if (mode == 2) {
                        if (g_00a6900a == 0) goto L114;
                    }
                    if (mode == 1) {
                        if (g_00a6900b != 0) goto LSpecial;
                    } else {
                        goto LSpecial;
                    }
L114:
                    if (mode == 2) {
                        if (g_004b5c58->w[0x23] == 0) goto L134;
                    }
                    if (mode != 1 || g_004b5c58->w[0x24] != 0) goto L140;
L134:
                    self->f30a = 0x2a;
                    goto Lend;
L140:
                    fn_40aca0();
                    goto Lend;
LSpecial:
                    fn_432580(self, 0x38);
                    goto Lend;
                }
            }
        }
    }
    if (fn_448a30(0x18)) {
        if (!(self->f24c & mask)) {
            fn_4325d0(self, 0x30);
            goto Lend;
        }
    }

L182:
    if (self->f305 == 0x14) {
        self->f2c0 = 0x32;
        changed = 1;
    } else {
        self->f2c0 = 0xc8;
    }
    {
        unsigned char probe;
        probe = self->f30a;
        b = 0x2a;
        if (probe != 0x35 && probe != (unsigned char)b) {
            if (fn_448a30(0x29)) {
                fn_40aca0();
                goto L266;
            }
            if (g_00a68fc2 == 0) {
                if (fn_448a30(0x15)) goto L203;
                if (g_00a68fc2 == 0) goto L23e;
            }
            if (!fn_448a30(0x16)) goto L23e;
L203:
            {
                short mode;
                mode = g_00a68fc2;
                if (mode == 0) {
                    if (g_00a69008 == 0) {
                        fn_40aca0();
                        goto L23e;
                    }
                    self->f30b = 0x7f;
                    self->f298 &= ~0x18u;
                } else if (mode == 3) {
                    if (g_004b5c58->w[0x22] == 0) {
                        if (self->f30a != (unsigned char)b) {
                            self->f30b = 0x7f;
                            self->f30a = (unsigned char)b;
                        }
                    } else if (self->f30a != 0x2d) {
                        int low;
                        low = (int)self->f2f3 << 16;
                        self->f30b = 0x7f;
                        self->f30a = 0x2d;
                        fn_424b60(0, 0x2e, 0, low | 0xa09);
                    }
                    goto L23e;
                } else {
                    int idx;
                    idx = mode;
                    if (g_00a6900c[-idx] == 0) {
                        if (g_004b5c58->w[0x25 - idx] == 0) {
                            self->f30a = (unsigned char)b;
                            goto L23e;
                        }
                        fn_40aca0();
                        goto L23e;
                    }
                }
            }
            self->f30a = 0x2b;
L23e:
            if (g_00a68fc2 == 3) {
                if (!fn_448a30(0x16)) {
                    if (self->f30a == 0x2d) {
                        fn_40bb70(self);
                    }
                }
            }
        }
L266:
        if (changed) goto Lend;
        if (self->f294 & 0x20000) goto Lend;
        {
            unsigned char p;
            p = self->f309;
            if (p == 0x35) goto Lend;
            if (p == 0x37) goto Lend;
            if (p == 0x34) goto Lend;
            if (p == 0x36) goto Lend;
        }
        if (self->f305 == 0x1b) goto Lend;
        self->f305 = 0;
        self->f309 = 0;
    }

Lend:
    if (g_004c6560->w2c2 <= 0) {
        fn_42f560((void *)g_004c6560, 0x12, 0x100000);
    }
    g_004c64bc = g_004c64c0;
    return g_004c64c0;
}
