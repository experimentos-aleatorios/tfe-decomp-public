/*
 * probes/r_498cb0/READABLE.c -- Clean C reconstruction of 0x00498cb0 (458 B code / 464 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498cb0..0x00498e80 (TU 101, GAME).
 * - Semantics: start_pass_fdctmgr(cinfo) from IJG libjpeg jcdctmgr.c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Entry {          /* stride 0x54 */
    unsigned char pad00[0x10];
    int           type;         /* 0x10 */
    unsigned char pad14[0x40];
} Entry;

typedef struct Vtbl {
    void  (__fastcall *method0)(void *self);   /* 0x00 */
    unsigned char pad04[0x10];
    int           err;          /* 0x14 */
    int           arg;          /* 0x18 */
} Vtbl;

typedef struct Heap {
    void *(__fastcall *alloc)(void *self, int one, int size);  /* 0x00 */
} Heap;

typedef struct Obj {
    Vtbl          *vtbl;        /* 0x00 */
    Heap          *heap;        /* 0x04 */
    unsigned char  pad08[0x34 - 0x08];
    int            count;       /* 0x34 */
    unsigned char  pad38[0x3c - 0x38];
    Entry         *entries;     /* 0x3c */
    unsigned short *out[4];     /* 0x40 */
    unsigned char  pad50[0xbc - 0x50];
    int            mode;        /* 0xbc */
    unsigned char  padc0[0x160 - 0xc0];
    int          **slots;       /* 0x160 */
} Obj;

extern const double g_004aaf58[8];   /* filter coefficient table */
extern const double g_004aaf98;      /* 8.0 : output scale          */
extern const double g_004aafa0;      /* 1.0 : normalising divisor   */
extern const short  g_004aaed8[64];  /* signed Q11 ramp weights     */

void __fastcall t_498cb0(Obj *o)
{
    int i;
    int **slots = o->slots;
    Entry *e = o->entries;

    for (i = 0; i < o->count; i++, e = (Entry *)((char *)e + 0x54)) {
        int type = e->type;
        unsigned short *src;

        if (type < 0 || type >= 4 || o->out[type] == 0) {
            o->vtbl->err = 0x33;
            o->vtbl->arg = type;
            o->vtbl->method0(o);
        }

        src = o->out[type];

        switch (o->mode) {
        case 0:
            if (slots[type + 3] == 0)
                slots[type + 3] = o->heap->alloc(o, 1, 0x100);
            {
                int *dst = slots[type + 3];
                int k;
                for (k = 0; k < 0x40; k++)
                    dst[k] = src[k] << 3;
            }
            break;

        case 1:
            if (slots[type + 3] == 0)
                slots[type + 3] = o->heap->alloc(o, 1, 0x100);
            {
                int *dst = slots[type + 3];
                int k;
                for (k = 0; k < 0x40; k++)
                    dst[k] = (src[k] * g_004aaed8[k] + 0x400) >> 11;
            }
            break;

        case 2:
            if (slots[type + 8] == 0)
                slots[type + 8] = o->heap->alloc(o, 1, 0x100);
            {
                int *dst = slots[type + 8];
                int row, col;
                int k = 0;

                for (row = 0; row < 8; row++)
                    for (col = 0; col < 8; col++, k++)
                        ((float *)dst)[k] = (float)(g_004aafa0 /
                            ((double)src[k] * g_004aaf58[row] * g_004aaf58[col] * g_004aaf98));
            }
            break;

        default:
            o->vtbl->err = 0x2f;
            o->vtbl->method0(o);
            break;
        }
    }
}
