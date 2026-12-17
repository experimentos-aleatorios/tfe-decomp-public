/*
 * probes/r_40a280/cand.c
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040a280..0x0040a2d6 (TU 0).
 * - __fastcall(entity, flag): fn_410eb0(entity, 0x1e, 0x1d, 0xc000).
 *   On success stores result at +0x1e8. If flag==0 and result matches +0xa8,
 *   substitutes +0xa4 into +0x1e8 and stores flag into +0x1ec; otherwise
 *   stores +0xa8 (when flag==0, mismatch) and/or sets +0x1ec = 0.
 * - MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */
typedef struct Obj410eb0 { char pad0[0x30]; void *slots[1]; } Obj410eb0;
typedef struct Obj40a280 {
    char pad0[0xa4]; void *f_a4; void *f_a8;
    char pad1[0x13c]; void *f_1e8; int f_1ec;
} Obj40a280;
extern void *__fastcall fn_410eb0(Obj410eb0 *obj, int idx1, int idx2, int delta);
int __fastcall t_40a280(Obj40a280 *s, int flag)
{
    void *r;
    int nonzero;
    r = fn_410eb0((Obj410eb0 *)s, 0x1e, 0x1d, 0xc000);
    if (r) {
        s->f_1e8 = r;
        nonzero = (flag != 0);
        if (nonzero) goto setzero;
        if (r == s->f_a8) {
            s->f_1ec = flag;
            s->f_1e8 = s->f_a4;
            return (int)s->f_a4;
        }
        s->f_1e8 = s->f_a8;
setzero:
        s->f_1ec = 0;
    }
    return (int)r;
}
