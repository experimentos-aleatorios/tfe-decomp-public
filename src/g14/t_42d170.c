/*
 * probes/r_42d170/cand.c -- Clean C reconstruction of 0x0042d170 (98 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d170..0x0042d1e0 (TU 14, 98 B code / 112 B span).
 * - Semantics: Calls fn_42d150 on wrapper, dereferences inner pointer, checks
 *   0x100000 flag; if not set, sets it and calls fn_42d150 on four fixed
 *   subfields (+0x0c..+0x18) and then on `count` (+2) 4-byte items at +0x1c.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_42d150(void *p);

typedef struct Inner {
    unsigned char pad0[2];
    unsigned char count;        /* +0x02 */
    unsigned char pad3[5];
    unsigned int flags;         /* +0x08 */
    unsigned char field0c[4];   /* +0x0c */
    unsigned char field10[4];   /* +0x10 */
    unsigned char field14[4];   /* +0x14 */
    unsigned char field18[4];   /* +0x18 */
    unsigned char items[1];     /* +0x1c */
} Inner;

typedef struct Wrapper {
    Inner *inner;               /* +0x00 */
} Wrapper;

void __fastcall t_42d170(Wrapper *self)
{
    Inner *p;
    unsigned int flags;
    int i;
    unsigned char *item;

    fn_42d150(self);
    p = self->inner;
    flags = p->flags;
    if (flags & 0x100000) {
        return;
    }
    p->flags = flags | 0x100000;
    fn_42d150(&p->field0c);
    fn_42d150(&p->field10);
    fn_42d150(&p->field14);
    fn_42d150(&p->field18);
    item = p->items;
    i = 0;
    if (p->count > 0) {
        do {
            fn_42d150(item);
            i++;
            item += 4;
        } while (i < (int)p->count);
    }
}
