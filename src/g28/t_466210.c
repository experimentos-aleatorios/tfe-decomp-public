/*
 * probes/r_466210/cand.c -- Clean C reconstruction of 0x00466210 (53 B code / 64 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466210..0x00466245 (TU 28, GAME).
 * - Semantics: Guarded dispatch. If the object's tag matches the expected
 *   sentinel (0x00A86160), forwards to fn_45e1f0 with a sub-object at +0x5B0
 *   and bounds derived from its w/h fields; otherwise tail-calls fn_45e830
 *   with the tag.
 * - Direct callers: 1. Callees: fn_45e1f0, fn_45e830.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj466210 {
    struct Obj466210 *tag;
    char pad4[0x5AC];
    struct Sub466210 *sub;
} Obj466210;

typedef struct Sub466210 {
    int f0;
    int w;
    int h;
} Sub466210;

extern Obj466210 g_00a86160;
extern void __fastcall fn_45e1f0(Sub466210 *sub, void *vtable, int a3, int a4,
                                 int w1, int h1, int a7, int a8, int a9);
extern void __fastcall fn_45e830(Obj466210 *obj);

void __fastcall t_466210(Obj466210 *obj)
{
    Obj466210 *tag;

    tag = obj->tag;
    if (tag == &g_00a86160) {
        Sub466210 *sub;

        sub = obj->sub;
        fn_45e1f0(sub, tag->tag, 0, 0, sub->w - 1, sub->h - 1, 0, 0, 0);
        return;
    }
    fn_45e830(tag);
}
