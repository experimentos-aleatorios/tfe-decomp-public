/*
 * probes/r_42f760/cand.c -- Clean C reconstruction of 0x0042f760 (68 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042f760..0x0042f7a4 (TU 14, GAME), 4 direct callers.
 * - Semantics: Calls fn_40bb70 on object, clears bits 0x1800 in flags at +0x294
 *   and bit 0x20 in flags at +0x248, clears word at +0x2b8, calls fn_410b30,
 *   then tail-calls-through fn_42f720 with the original second argument.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj {
    unsigned char pad0[0x248];
    unsigned int f248;         /* 0x248 */
    unsigned char pad24c[0x48];
    unsigned int f294;         /* 0x294 */
    unsigned char pad298[0x20];
    short f2b8;                /* 0x2b8 */
} Obj;

extern void __fastcall fn_40bb70(Obj *o);
extern void __fastcall fn_410b30(Obj *o);
extern void __fastcall fn_42f720(Obj *o, unsigned int x);

void __fastcall t_42f760(Obj *o, unsigned int x)
{
    unsigned int v294;
    unsigned int v248;

    fn_40bb70(o);
    v294 = o->f294;
    v248 = o->f248;
    v294 &= 0xFFFFE7FF;
    v248 &= 0xFFFFFFDF;
    o->f294 = v294;
    o->f2b8 = 0;
    o->f248 = v248;
    fn_410b30(o);
    fn_42f720(o, x);
}
