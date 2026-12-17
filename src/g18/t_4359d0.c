/*
 * src/g18/t_4359d0.c -- Clean C reconstruction of 0x004359d0 (192 B, TU 18, GAME).
 * PORT NOTES: Initializes a textured quad primitive (PolyFT4) using display-width
 * flag bit 0x20000 in *g_004b5c58 (640 vs 320), UV/clut tables g_00a365dc/g_00a31b50,
 * and queues it via fn_454d20.
 */
extern unsigned int *g_004b5c58;
extern int g_00a365dc;
extern unsigned short g_00a31b50[];
extern void __fastcall fn_454d20(void *, void *);

typedef struct {
    int f0;
    int color;
    short w8;
    short wa;
    unsigned char cb;
    unsigned char cd;
    short we;
    short w10;
    short w12;
    unsigned char c14;
    unsigned char c15;
    short w16;
    short w18;
    short w1a;
    unsigned char c1c;
    unsigned char c1d;
    short pad1e;
    short w20;
    short w22;
    unsigned char c24;
    unsigned char c25;
} Obj;

void __fastcall t_4359d0(Obj *p, void *q, int arg)
{
    unsigned int flags;
    unsigned char hi;
    unsigned short axv;
    int edxv;

    flags = (*g_004b5c58 & 0x20000u) ? 0x280u : 0x140u;
    p->color = 0x2c808080;
    hi = ((unsigned char *)p)[7];
    hi = (unsigned char)((hi & 0xfe) | 0x02);
    ((unsigned char *)p)[7] = hi;
    {
        unsigned short zero = 0;
        unsigned short h = 0x100;
        p->wa = p->w12 = p->w8 = p->w18 = zero;
        p->w22 = p->w1a = h;
    }
    p->w10 = p->w20 = (short)flags;
    {
        unsigned char sp = 0x20;
        unsigned char a = 0xa0;
        p->c14 = p->c24 = p->c1c = p->cb = sp;
        p->c1d = p->c25 = p->cd = p->c15 = a;
    }

    edxv = g_00a365dc - 1;
    axv = (unsigned short)arg;
    axv >>= 1;
    p->w16 = (short)edxv;
    if (axv == 0x10) {
        edxv |= 0x60;
        p->w16 = (short)edxv;
        axv = 0x0f;
    } else {
        edxv |= 0x40;
        p->w16 = (short)edxv;
    }

    p->we = g_00a31b50[axv];
    fn_454d20(q, p);
}
