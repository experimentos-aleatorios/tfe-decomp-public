/*
 * probes/r_425d80/cand.c -- Candidate for PC.EXE VA 0x00425d80 (137 B, TU 13)
 *
 * PORT NOTES:
 * - __fastcall, ecx = self
 * - Animates sprite frame: increments f38 every 3 ticks, cycles 0-3,
 *   resets on wrap. Calls fn_425830 for drawing and fn_425720.
 * - Globals: g_00a5c66a (short), g_00a2d7ec (int).
 */

extern short g_00a5c66a;
extern int g_00a2d7ec;

extern void __fastcall fn_425830(void *self, unsigned char b, unsigned char a1, unsigned char a2, unsigned char a3, unsigned short flag);
extern void __fastcall fn_425720(void *self, int a2, int a3, int a4);

typedef struct Sub4 {
    char pad0[0x38];
    void *f38;
} Sub4;

typedef struct Sub10 {
    char pad0[4];
    Sub4 *f4;
} Sub10;

typedef struct Obj {
    short f0;
    char pad2[0x0e];
    Sub10 *f10;
    char pad14[8];
    short f1c;
    short f1e;
    short f20;
    char pad22[0x16];
    short f38;
    char pad3a[2];
    short f3c;
    char pad3e[2];
    int f40;
    int f44;
} Obj;

void __fastcall t_425d80(Obj *self)
{
    int frame;
    unsigned short cx;
    int tick;

    if (self->f40 == 2) {
        self->f38++;
        if (self->f38 == 4) {
            self->f40 = 0;
            self->f0 = 0;
            return;
        }
        self->f40 = 0;
    }

    self->f40++;
    cx = (unsigned short)self->f3c;
    frame = (int)self->f38;
    tick = self->f40;

    {
        int b = ((frame & 1) + 4) << 5;
        int a1 = ((frame & 2) + 4) << 4;
        fn_425830(
            self->f10->f4->f38,
            (unsigned char)b,
            (unsigned char)a1,
            0x1f,
            0x1f,
            cx
        );
    }

    self->f1c = 0;
    self->f1e = (short)(0x400 - g_00a5c66a);
    self->f20 = 0xc00;
    fn_425720(self, g_00a2d7ec, self->f44, 1);
}
