typedef struct Out {
    unsigned char pad0[8];
    short f08;
    short f0a;
    unsigned char padc[2];
    short f0e;
    short f10;
    short f12;
    unsigned char pad14[2];
    short f16;
    short f18;
    short f1a;
    unsigned char pad1c[4];
    short f20;
    short f22;
    unsigned char pad24[4];
} Out;

typedef struct Ctx {
    Out items[2];
    unsigned short arr[32];
    unsigned short f90;
    short f92;
} Ctx;

extern void __fastcall fn_454d20(void *a, void *b);

void __fastcall t_4027b0(Ctx *a, void *b, int idx)
{
    Out *out;
    unsigned short clut;
    unsigned short idx_clut;
    short tpage;

    out = &a->items[idx];
    tpage = a->f92;
    idx_clut = a->f90 >> 1;
    out->f16 = tpage;
    if (idx_clut == 0x10) {
        out->f16 |= 0x60;
        idx_clut = 0x0f;
    } else {
        out->f16 |= 0x40;
    }
    clut = a->arr[idx_clut];
    out->f0e = clut;
    out->f12 = 0;
    out->f0a = 0;
    out->f18 = 0;
    out->f08 = 0;
    out->f1a = 0xf0;
    out->f22 = 0xf0;
    out->f20 = 0x140;
    out->f10 = 0x140;
    fn_454d20(b, out);
}
