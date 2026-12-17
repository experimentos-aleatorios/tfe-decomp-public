/*
 * src/g00/t_40b380.c -- Clean C reconstruction of PC.EXE 0x0040b380
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040b380..0x0040b89f (TU 0, GAME; 1,307 B code / 1,312 B span).
 * - Semantics: secondary player/actor input & state-machine tick. Saves timer
 *   g_004c64c0 = fn_448d60(0, 1), updates animation (fn_41ba30), exits early if
 *   fn_40a920 or fn_435530 returns nonzero, handles climbing/ledge mode (f2f1 & 3),
 *   hang/grab probe (key 0x12 -> fn_43b0f0), normal action key dispatch when
 *   f2c0 > 50, state resets when idle/out-of-window, updates global camera/hud
 *   trigger via fn_42f560, and saves g_004c64bc = g_004c64c0.
 * - Callees: fn_448d60, fn_41ba30, fn_40a920, fn_435530, fn_448a30, fn_432440,
 *   fn_43b0f0, fn_410c40, fn_432580, fn_40a340, fn_432530, fn_4325d0, fn_42f560.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 1312/1312 B span, 0 differing bytes, 57 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */
typedef struct OutRec {
    unsigned int flags;
    unsigned short f4;
    short f6;
    unsigned int f8;
    unsigned int fc;
} OutRec;

typedef struct Obj40b380 {
    unsigned char pad0[0x21a];
    short f21a;
    unsigned char pad21c[0x248 - 0x21c];
    unsigned char f248;
    unsigned char pad249[0x24c - 0x249];
    unsigned int f24c;
    unsigned char pad250[0x294 - 0x250];
    unsigned int f294;
    unsigned char pad298[0x2b6 - 0x298];
    short f2b6;
    short f2b8;
    unsigned char pad2ba[0x2bc - 0x2ba];
    short f2bc;
    short f2be;
    short f2c0;
    short f2c2;
    unsigned char pad2c4[0x2ec - 0x2c4];
    unsigned char f2ec;
    unsigned char pad2ed[0x2f1 - 0x2ed];
    unsigned char f2f1;
    unsigned char pad2f2[0x304 - 0x2f2];
    unsigned char f304;
    unsigned char f305;
    unsigned char f306;
    unsigned char pad307;
    unsigned char f308;
    unsigned char f309;
} Obj40b380;

extern int g_004c64bc;
extern int g_004c64c0;
extern Obj40b380 *g_004c6560;
extern unsigned char g_00a366d8;
extern unsigned char g_00a366db;
extern int g_00a69288;

extern int __fastcall fn_448d60(int a, int b);
extern void __fastcall fn_41ba30(Obj40b380 *p);
extern int __fastcall fn_40a920(Obj40b380 *p);
extern short __fastcall fn_435530(Obj40b380 *p);
extern int __fastcall fn_448a30(int key);
extern void __fastcall fn_432440(Obj40b380 *p, int val);
extern void __fastcall fn_43b0f0(short idx, OutRec *out);
extern int __fastcall fn_410c40(Obj40b380 *p);
extern void __fastcall fn_432580(Obj40b380 *p, unsigned int val);
extern int __fastcall fn_40a340(Obj40b380 *p);
extern void __fastcall fn_432530(Obj40b380 *p, unsigned int val);
extern void __fastcall fn_4325d0(Obj40b380 *p, int val);
extern void __fastcall fn_42f560(Obj40b380 *p, int a, int b);

void __fastcall t_40b380(Obj40b380 *self)
{
    g_004c64c0 = fn_448d60(0, 1);
    fn_41ba30(self);
    if (fn_40a920(self) != 0 || fn_435530(self) != 0) {
        goto end;
    }
    if ((self->f294 & 0x1000) || (self->f248 & 0x20) || self->f2ec != 0) {
        goto reset;
    }
    if ((self->f2f1 & 0x3) != 0) {
        if (fn_448a30(0x14)) {
            g_00a69288 = 1;
            self->f2f1 = 0;
            self->f305 = 0x1a;
            self->f294 &= ~0x8;
        } else if (fn_448a30(1)) {
            self->f2f1 = 1;
            self->f305 = 0x18;
            self->f309 = 0;
        } else if (fn_448a30(2)) {
            self->f2f1 = 1;
            self->f305 = 0x19;
            self->f309 = 0;
        } else if (fn_448a30(3)) {
            fn_432440(self, 0x24);
        } else if (fn_448a30(4)) {
            fn_432440(self, 0x25);
        } else {
            goto reset;
        }
        goto end;
    }
    if (fn_448a30(0x12)) {
        if (self->f305 == 0x14 || self->f305 == 0x15) {
            OutRec out;
            fn_43b0f0(self->f2bc, &out);
            if ((out.flags & 0x2000) != 0) {
                int sum = self->f2b6 + self->f2b8;
                int lim = (self->f21a >> 4) + sum + 200;
                if (sum <= out.f6 && lim >= out.f6) {
                    g_00a366d8 = 0;
                    goto end;
                }
            }
            self->f305 = 0;
            self->f2c0 = 200;
        } else {
            self->f305 = 0x14;
        }
        goto end;
    }
    if (self->f2c0 <= 50) {
        goto reset;
    }
    if ((self->f304 != 2 && self->f304 != 3 && self->f304 != 4 && self->f304 != 9) ||
        (self->f294 & 0x100) != 0)
    {
        if (fn_448a30(0x20) && g_00a366db && fn_410c40(self)) {
            self->f309 = 0x52;
            g_00a366db = 0;
            goto end;
        }
        if (fn_448a30(0x1b)) {
            fn_432580(self, 0x3c);
            goto end;
        }
        if (fn_448a30(0x1a)) {
            fn_432580(self, 0x3e);
            goto end;
        }
        if (fn_448a30(0x10)) {
            if (fn_40a340(self)) {
                self->f305 = 0x0d;
            } else {
                self->f305 = 0x0e;
            }
            goto end;
        }
        if (fn_448a30(5)) {
            self->f24c |= 0x200;
            fn_432440(self, 2);
            goto end;
        }
        if (fn_448a30(6)) {
            self->f24c |= 0x200;
            fn_432440(self, 3);
            goto end;
        }
        if (fn_448a30(0)) {
            self->f305 = 1;
            goto end;
        }
        if (fn_448a30(7)) {
            fn_432440(self, 4);
            goto end;
        }
        if (fn_448a30(8)) {
            self->f305 = 5;
            goto end;
        }
        if (fn_448a30(0xb)) {
            fn_432530(self, 8);
            goto end;
        }
        if (fn_448a30(0xf)) {
            self->f305 = 0x0c;
            goto end;
        }
        if (fn_448a30(0x18)) {
            fn_4325d0(self, 0x30);
            goto end;
        }
        if (fn_448a30(0x19)) {
            fn_4325d0(self, 0x2e);
            goto end;
        }
        if (fn_448a30(9)) {
            fn_432440(self, 6);
            goto end;
        }
        if (fn_448a30(0xa)) {
            fn_432440(self, 7);
            goto end;
        }
    }
    if (self->f304 != 4 && fn_448a30(0xc)) {
        fn_432440(self, 9);
        goto end;
    }
    if (fn_448a30(3)) {
        fn_432440(self, 2);
        goto end;
    }
    if (fn_448a30(4)) {
        fn_432440(self, 3);
        goto end;
    }

reset:
    if (self->f305 == 0x14 || self->f305 == 0x15) {
        self->f2c0 = 50;
        if (fn_448a30(1)) {
            self->f305 = 0x15;
        } else if (fn_448a30(0x18)) {
            self->f309 = 0x54;
        } else {
            self->f305 = 0x14;
        }
    } else {
        self->f2c0 = 200;
        if (!(self->f294 & 0x20000) &&
            self->f309 != 0x35 && self->f309 != 0x37 &&
            self->f309 != 0x34 && self->f309 != 0x36 &&
            self->f305 != 0x1b)
        {
            self->f305 = 0;
            self->f309 = 0;
        }
    }

end:
    if (g_004c6560->f2c2 <= 0) {
        fn_42f560(g_004c6560, 0x12, 0x100000);
    }
    g_004c64bc = g_004c64c0;
}
