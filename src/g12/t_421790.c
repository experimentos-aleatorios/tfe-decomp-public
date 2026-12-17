/*
 * probes/r_421790/cand.c -- Clean C reconstruction of 0x00421790
 */

typedef struct ValueOwner {
    char pad00[0x18];
    struct ValueOwner *link;   /* +0x18 */
    char pad1c[0x200 - 0x1c];
    int x;                    /* +0x200 */
    char pad204[4];
    int y;                    /* +0x208 */
    char pad20c[0x2f2 - 0x20c];
    unsigned char idx;         /* +0x2f2 */
} ValueOwner;

extern unsigned char g_00a362da[];
extern int __fastcall fn_41ad00(ValueOwner *owner);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_44bed0(short b, short a, int c, int d);

int __fastcall t_421790(ValueOwner *self)
{
    ValueOwner *link;
    int dx;
    int dy;
    int v;
    int ae;
    int r;

    link = self->link;
    dx = (self->x - link->x) >> 8;
    dy = (self->y - link->y) >> 8;
    v = fn_41ad00(self);
    ae = fn_41ae90(dx, dy);
    ae = ae << 4;
    r = fn_44bed0(v, ae - 0x8000, 0xaaa, 0);
    if (r != 0) {
        int val;
        val = fn_4201e0(0xff);
        return val < (int)g_00a362da[self->idx << 4];
    }
    return 0;
}
