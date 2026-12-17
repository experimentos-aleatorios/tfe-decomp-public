/*
 * probes/r_498c20/READABLE.c -- Clean C reconstruction of 0x00498c20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498c20..0x00498ca7 (TU 101, 135 B code / 144 B span, GAME).
 * - Semantics: jinit_phuff_decoder / jinit_inverse_dct-style controller init:
 *   allocates 0x30-byte controller at cinfo+0x160 via mem->alloc_small(cinfo, 1, 0x30),
 *   sets vtable to 0x00498cb0, dispatches on cinfo->mode (+0xbc) (0, 1, 2, else
 *   ERREXIT 0x2f), and zeroes two 4-entry pointer arrays (+0x0c and +0x20).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (144/144 B span, 0 differing bytes, 7 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Obj30 {
    void *vtable;       /* 0x00 */
    void *fn04;         /* 0x04 */
    void *fn08;         /* 0x08 */
    void *arr0c[4];     /* 0x0c */
    void *fn1c;         /* 0x1c */
    void *arr20[4];     /* 0x20 */
} Obj30;

typedef struct This498c20 This498c20;

typedef struct MemMgr {
    void *(__fastcall *alloc_small)(This498c20 *cinfo, int pool_id, unsigned int sizeofobject);
} MemMgr;

typedef struct ErrMgr {
    void (__fastcall *error_exit)(This498c20 *cinfo);
    int pad04[4];
    int msg_code;
} ErrMgr;

struct This498c20 {
    ErrMgr *err;        /* 0x00 */
    MemMgr *mem;        /* 0x04 */
    char pad08[0xb4];   /* 0x08..0xbb */
    int mode;           /* 0xbc */
    char padc0[0xa0];   /* 0xc0..0x15f */
    Obj30 *obj160;      /* 0x160 */
};

extern void *g_00498cb0;
extern void *g_00499010;
extern void *g_0049c5d0;
extern void *g_00498e80;
extern void *g_0049c380;
extern void *g_0049bfb0;

void __fastcall t_498c20(This498c20 *self)
{
    Obj30 *obj;
    int i;

    obj = (Obj30 *)(*self->mem->alloc_small)(self, 1, sizeof(Obj30));
    self->obj160 = obj;
    obj->vtable = &g_00498cb0;

    switch (self->mode) {
    case 0:
        obj->fn04 = &g_00498e80;
        obj->fn08 = &g_0049bfb0;
        break;
    case 1:
        obj->fn04 = &g_00498e80;
        obj->fn08 = &g_0049c380;
        break;
    case 2:
        obj->fn04 = &g_00499010;
        obj->fn1c = &g_0049c5d0;
        break;
    default:
        self->err->msg_code = 0x2f;
        (*self->err->error_exit)(self);
        break;
    }

    for (i = 0; i < 4; i++) {
        obj->arr0c[i] = 0;
        obj->arr20[i] = 0;
    }
}
