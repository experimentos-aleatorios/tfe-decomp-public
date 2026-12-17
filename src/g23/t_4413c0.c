/* cand */
#include <stddef.h>

typedef struct Sprite {
    short w;
    unsigned short flg;
    unsigned char ncol;
    unsigned char cur;
    short x;
    short y;
    unsigned char th;
    unsigned char thMax;
    short frame;
    unsigned char t;
    unsigned char t2;
    unsigned short offs[1];
} Sprite;

extern int g_004c6548;
extern int g_004c6554;
extern Sprite *g_00a35f9c[32];
extern unsigned char *g_00a362a4;

extern void __fastcall fn_4574f0(void *dst, int zero, int z2, int x, int y, int w, int h);
extern int fn_49cc80(void);

void __fastcall t_4413c0(void)
{
    int delta;
    unsigned int i;
    Sprite *p;
    unsigned char *dst;

    delta = (g_004c6554 - g_004c6548) / 2;
    if (delta < 0)
        delta = 0;

    for (i = 0; i < 32; i++) {
        p = g_00a35f9c[i];
        if (p) {
            p->t += (unsigned char)delta;
            if (p->t >= p->th) {
                p->frame += (short)delta;
                p->t = 0;
                if (p->frame >= p->w || p->frame >= 16) {
                    p->frame = 0;
                    if (p->flg & 2)
                        p->t = (unsigned char)-(fn_49cc80() & 0x7f);
                }
            }
            if (p->flg & 4) {
                p->t2 += (unsigned char)delta;
                if (p->t2 >= p->thMax) {
                    p->t2 = 0;
                    p->cur++;
                    if (p->cur == p->ncol)
                        p->cur = 0;
                }
            }
            if (p->t == 0 || (p->t2 == 0 && (p->flg & 4))) {
                dst = g_00a362a4 + p->offs[p->frame] + 8;
                if ((p->flg & 4) && p->cur != 0) {
                    fn_4574f0(dst, 0, 0, p->x, p->y + p->ncol - p->cur, p->ncol, p->cur);
                    dst += (p->ncol * p->cur) >> 1;
                    fn_4574f0(dst, 0, 0, p->x, p->y, p->ncol, p->ncol - p->cur);
                } else {
                    fn_4574f0(dst, 0, 0, p->x, p->y, p->ncol, p->ncol);
                }
            }
        }
    }

    g_004c6548 += delta * 2;
}
