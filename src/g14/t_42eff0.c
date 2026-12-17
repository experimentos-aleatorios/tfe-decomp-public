/*
 * probes/r_42eff0/cand.c -- Clean C reconstruction of 0x0042eff0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042eff0..0x0042f053 (99 B code / 112 B span, TU 14, GAME)
 * - Semantics: copies 0x49 dwords from self+4 to g_00a37c40, calls fn_42e480,
 *   iterates self->count entries at stride (obj[3] + 0x30) starting at self+0x128,
 *   populating a global Outer array at 0xa37780 (stride 0x0c), calling fn_42e500
 *   and conditionally fn_42e4c0, then calls fn_42ddb0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>
#pragma intrinsic(memcpy)

typedef struct Outer {
    unsigned char pad0[4];
    void *inner;
    unsigned char pad8[4];
} Outer;

extern short g_00a37c40[];
extern Outer g_00a37780[];

extern void __cdecl fn_42e480(void);
extern int __fastcall fn_42e500(Outer *o);
extern void __fastcall fn_42e4c0(Outer *o);
extern void __fastcall fn_42ddb0(void *self);

void __fastcall t_42eff0(void *self)
{
    unsigned int count;
    unsigned char *p;
    Outer *o;
    unsigned int i;

    memcpy(&g_00a37c40[0], (unsigned char *)self + 4, 0x49 * 4);
    fn_42e480();

    count = *(unsigned int *)self;
    p = (unsigned char *)self + 0x128;
    if (count > 0) {
        o = &g_00a37780[0];
        for (i = count; i != 0; i--) {
            unsigned int step;
            o->inner = p;
            step = *(unsigned int *)(p + 0xc);
            if (fn_42e500(o)) {
                fn_42e4c0(o);
            }
            o++;
            p += step + 0x30;
        }
    }
    fn_42ddb0(self);
}
