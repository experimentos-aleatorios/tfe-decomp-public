/* PORT NOTES: PC.EXE 0x00445000..0x0044514F (336B span). __fastcall(ecx=self).
 * If the entity has flag 8, fetch a packed point list and forward screen
 * offsets for each pair to fn_444db0; otherwise forward the single
 * position derived from the entity and its sub-object.
 */

typedef struct Sub {
    char pad[0xa];
    short a;    /* 0x0a */
    short c;    /* 0x0c */
} Sub;

typedef struct Ent {
    Sub *sub;              /* 0x00 */
    char pad04[8];        /* 0x04 */
    int pts[24];           /* 0x0c */
    short pad6c;           /* 0x6c */
    short f6e;             /* 0x6e */
    short f70;             /* 0x70 */
    short pad72[3];        /* 0x72 */
    short f78;             /* 0x78 */
    unsigned char flags;   /* 0x7a */
} Ent;

extern int __fastcall fn_445970(short index, short *out);
extern void __fastcall fn_444db0(Ent *self, int a, int b, short *pts, int n);

#define CV(v) ((v) / 512 * 512 / 8)

void __fastcall t_445000(Ent *self)
{
    Ent *saved;
    int n;
    int buf[8];
    int i;

    saved = self;
    if (self->flags & 8) {
        n = fn_445970(self->f78, (short *)buf);
        i = 0;
        if (--n > 0) {
            do {
                int v = self->pts[i];
                short lo = (short)v;
                short hi = (short)(v >> 16);
                int a = lo / 512 + CV(hi);
                int b;
                v = buf[i];
                lo = (short)v;
                hi = (short)(v >> 16);
                b = lo / 512 + CV(hi);
                fn_444db0(saved, a, b, (short *)buf, i);
                i++;
            } while (i < n);
        }
    } else {
        Sub *s = self->sub;
        fn_444db0(self,
                   CV(self->f70) - self->f6e / 512,
                   CV(s->c) - s->a / 512,
                   0, 0);
    }
}
