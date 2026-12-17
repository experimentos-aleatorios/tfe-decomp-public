/*
 * t_432ad0
 * PORT NOTES: register-scope pass; the 16-bit state word is updated through a
 * short pointer so MSVC keeps it in ax across the two flag stores.
 */
typedef struct Obj {
    unsigned char pad0[0x248];
    int flags248;
    unsigned char pad24c[0x294 - 0x24c];
    unsigned char b294;
    unsigned char pad295[0x2c2 - 0x295];
    unsigned short w2c2;
    unsigned char pad2c4[0x304 - 0x2c4];
    unsigned char b304;
} Obj;

typedef struct Ctx {
    int flags0;
    unsigned char pad4[2];
    unsigned char unk6;
} Ctx;

extern Ctx *g_004b5c58;
extern unsigned short g_00a68fc4;
extern unsigned short g_00a68fcc;
extern unsigned char g_00a366d8;
extern int g_004c63cc;
extern int g_004c64a8;
extern unsigned char g_004b5728[];

extern void __fastcall fn_44db70(void);
extern void __fastcall fn_4353c0(void);
extern void __fastcall fn_4423d0(void *p, int n);
extern int __fastcall fn_4327b0(Obj *o);

int __fastcall t_432ad0(Obj *o)
{
    int flags;
    short *p;

    if (g_004b5c58->unk6 == 0)
        return 1;

    flags = o->flags248;
    if ((flags & 1) && (flags & 0x100000) && o->b304 == 0x12 && (o->b294 & 0x10)) {
        flags |= 0x80000;
        o->flags248 = flags;
    }

    flags = o->flags248;
    if ((flags & 0x200000) && (o->b294 & 0x10)) {
        flags |= 0x80000;
        o->flags248 = flags;
    }

    if (o->flags248 & 0x80000) {
        o->w2c2 = 0;
        g_00a68fcc = 0;
    }

    if (!(g_004b5c58->flags0 & 0x2000)) {
        if (o->w2c2 == 0 && (o->flags248 & 1) && (g_004b5c58->flags0 & 8)) {
            g_004b5c58->unk6 = 0;
            if (g_004b5c58->flags0 & 8) {
                fn_44db70();
            }
            return 1;
        }

        if (!(o->flags248 & 0x80000))
            return 0;

        fn_4353c0();
        p = (short *)&g_00a68fc4;
        *p |= 8;
        g_00a366d8 = 0;
        g_004c63cc = 0;
        *p &= ~0x10;

        if (!(o->flags248 & 0x700000))
            return 0;

        if (g_004b5c58->flags0 & 0x800) {
            if (fn_4327b0(o))
                return 1;
        } else {
            if (g_004b5c58->flags0 & 0x600)
                return 0;

            if (!(g_004b5c58->flags0 & 0x1000000) && !(g_004b5c58->flags0 & 8))
                g_004b5c58->unk6--;

            if (g_004b5c58->unk6 != 0) {
                g_004b5c58->flags0 |= 0x200;
                g_004c64a8 = 4;
            } else {
                g_004b5c58->flags0 |= 0x400;
                g_004c64a8 = 5;
            }
            fn_4423d0(&g_004b5728[g_004c64a8 * 16], 0x10);
        }
    }
    return 0;
}
