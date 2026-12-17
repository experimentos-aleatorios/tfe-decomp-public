/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00425fd0..0x004260e0 (TU 13, 259 B code / 272 B span).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct Sub {
    unsigned char pad00[0xc];
    short f0c;
    short f0e;
    short f10;
    unsigned char pad12[2];
    short f14;
    short f16;
    short f18;
    unsigned char pad1a[6];
    int f20;
} Sub;

typedef struct Obj {
    short f00;
    unsigned char pad02[0xe];
    Sub *f10;
    short f14;
    short f16;
    short f18;
    unsigned char pad1a[2];
    short f1c;
    short f1e;
    short f20;
    unsigned char pad22[0xa];
    short f2c;
    short f2e;
    short f30;
    unsigned char pad32[4];
    short f36;
    short f38;
    unsigned char pad3a[6];
    int f40;
    int f44;
} Obj;

extern short g_00a31ad0[];
extern short g_00a37c40;
extern short g_00a5c66a;
extern int g_00a2d7ec;

extern void __fastcall fn_418ae0(void *obj, int flags, int extra);
extern void __fastcall fn_425720(Obj *self, int a2, int a3, int a4);
extern void __fastcall fn_44dca0(int a, void *b, void *c, short d);

void __fastcall t_425fd0(Obj *self)
{
    int idx;
    short ax;
    short dx;
    int a3;

    ax = self->f38;
    idx = ax / 96;
    self->f36 = g_00a31ad0[idx];
    self->f38 = (short)(ax + 0x60);

    if (self->f40 == 0) {
        self->f40 = 1;
        self->f10->f0c = (short)-self->f14;
        self->f10->f0e = self->f16;
        self->f10->f10 = self->f18;
        self->f10->f14 = 0x4000;
        self->f10->f16 = 0x4000;
        self->f10->f18 = (short)(0x8000 - self->f1e);
        self->f10->f20 = self->f44;
        fn_418ae0(self->f10, 0x202, g_00a37c40);
    }

    if (self->f38 > 0x5a0) {
        self->f00 = 0;
        return;
    }

    ax = self->f38;
    ax = (short)(ax + ax);
    dx = 0x400;
    self->f2c = ax;
    self->f2e = ax;
    self->f30 = ax;
    a3 = self->f44;
    self->f1c = 0;
    dx = (short)(dx - g_00a5c66a);
    self->f1e = dx;
    self->f20 = 0xc00;
    fn_425720(self, g_00a2d7ec, a3, 0);

    {
        short cx = self->f2c;
        cx = (short)(cx >> 3);
        fn_44dca0(0, self->f10, self, cx);
    }
}
