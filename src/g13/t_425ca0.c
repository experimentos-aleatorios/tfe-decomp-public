typedef struct Sub4 { char pad0[0x38]; void *f38; } Sub4;
typedef struct Sub10 { char pad0[4]; Sub4 *f4; } Sub10;
typedef struct Obj {
    short f0; char pad2[2]; short f4; short f6; char pad8[8];
    Sub10 *f10; char pad14[8];
    short f1c; short f1e; short f20;
    char pad22[0x16];
    short f38; char pad3a[2]; short f3c; char pad3e[2];
    int f40; int f44;
} Obj;

extern short g_00a5c66a;
extern int g_00a2d814;
extern void __fastcall fn_425830(void *self, unsigned char b, unsigned char a1, unsigned char a2, unsigned char a3, unsigned short flag);
extern void __fastcall fn_425720(Obj *self, int a2, int a3, int a4);
extern void __fastcall fn_44dca0(int ecx, int edx, int a, short b);

void __fastcall t_425ca0(Obj *self)
{
    if (self->f40 == 2) {
        self->f38++;
        if (self->f38 == 7) {
            self->f0 = 0;
            return;
        }
        self->f40 = 0;
    }

    self->f40 = self->f40 + 1;

    {
        int b = ((self->f38 & 1) + 2) << 6;
        int a1 = (self->f38 & 6) << 5;
        fn_425830(self->f10->f4->f38, (unsigned char)b, (unsigned char)a1, 0x3f, 0x3f, self->f6);
    }

    {
        short *p = *(short **)((char *)self->f10->f4->f38 + 8);
        short v = self->f4;
        p[10] = v; p[2] = v; p[4] = v; p[0] = v;
        v = (short)-self->f4;
        p[14] = v; p[6] = v; p[12] = v; p[8] = v;
    }

    self->f1c = 0;
    self->f1e = (short)(0x400 - g_00a5c66a);
    self->f20 = 0x0c00;
    fn_425720(self, g_00a2d814, self->f44, 1);
    if (self->f3c)
        fn_44dca0(0, 0, 0, self->f3c);
}
