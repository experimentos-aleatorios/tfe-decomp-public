/*
 * src/g101/t_49b180.c -- Clean C reconstruction of 0x0049b180
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0049b180..0x0049b350 (464 B span, TU 101, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

/* t_49b180 - block/clip layout setup */

typedef struct ErrorSink {
    void (__fastcall *report)(void *frame); /* 0x00 */
    int pad0[4];                            /* 0x04 */
    int code;                               /* 0x14 */
    int arg1;                               /* 0x18 */
    int arg2;                               /* 0x1c */
} ErrorSink;

typedef struct Layer {
    int pad0[2];    /* 0x00 */
    int width;      /* 0x08 */
    int height;     /* 0x0c */
    int pad1[3];    /* 0x10 */
    unsigned int crop_w; /* 0x1c */
    unsigned int crop_h; /* 0x20 */
    int pad2[4];    /* 0x24 */
    int blocks_x;   /* 0x34 */
    int blocks_y;   /* 0x38 */
    int blocks;     /* 0x3c */
    int stride;     /* 0x40 */
    int rem_x;      /* 0x44 */
    int rem_y;      /* 0x48 */
} Layer;

typedef struct Frame {
    ErrorSink *sink;    /* 0x00 */
    int pad0[5];        /* 0x04 */
    int size_x;         /* 0x18 */
    int size_y;         /* 0x1c */
    int pad1[40];       /* 0x20 */
    int limit;          /* 0xc0 */
    int scale;          /* 0xc4 */
    int pad2[6];        /* 0xc8 */
    int src_w;          /* 0xe0 */
    int src_h;          /* 0xe4 */
    int pad3;           /* 0xe8 */
    int count;          /* 0xec */
    Layer *layers[4];   /* 0xf0 */
    int block_w;        /* 0x100 */
    int block_h;        /* 0x104 */
    int list_len;       /* 0x108 */
    int list[16];       /* 0x10c */
} Frame;

extern int __fastcall fn_4969b0(int value, int divisor);

void __fastcall t_49b180(Frame *f)
{
    int i, k, n, rem;

    if (f->count == 1) {
        Layer *p = f->layers[0];

        f->block_w = p->crop_w;
        f->block_h = p->crop_h;
        rem = p->crop_h % p->height;
        p->blocks_x = 1;
        p->blocks_y = 1;
        p->blocks = 1;
        p->stride = 8;
        p->rem_x = 1;
        p->rem_y = rem ? rem : p->height;
        f->list_len = 1;
        f->list[0] = 0;
    } else {
        if (f->count <= 0 || f->count > 4) {
            f->sink->code = 0x18;
            f->sink->arg1 = f->count;
            f->sink->arg2 = 4;
            f->sink->report(f);
        }
        f->block_w = fn_4969b0(f->size_x, f->src_w << 3);
        f->block_h = fn_4969b0(f->size_y, f->src_h << 3);
        f->list_len = 0;
        for (i = 0; i < f->count; i++) {
            Layer *p = f->layers[i];

            p->blocks_x = p->width;
            p->stride = p->width << 3;
            p->blocks_y = p->height;
            n = p->width * p->height;
            p->blocks = n;
            rem = p->crop_w % p->width;
            p->rem_x = rem ? rem : p->width;
            rem = p->crop_h % p->height;
            if (rem == 0)
                rem = p->height;
            p->rem_y = rem;
            if (f->list_len + n > 10) {
                f->sink->code = 0xb;
                f->sink->report(f);
            }
            while (n-- > 0)
                f->list[f->list_len++] = i;
        }
    }

    if (f->scale > 0) {
        n = f->scale * f->block_w;
        if (n >= 0xffff)
            n = 0xffff;
        f->limit = n;
    }
}
