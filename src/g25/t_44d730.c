/*
 * probes/r_44d730/cand.c -- Clean C reconstruction of 0x0044d730 (121 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d730..0x0044d7a9 (TU 25, GAME).
 * - Semantics: conditional action on object; checks flag at +0x250, global gate,
 *   calls helpers, clears bits, triggers fn_44d650 and fn_44d580.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned int *g_004b5c58;
extern int g_004c6560;

struct Obj44d730 {
    char pad0[0x250];
    unsigned int flags250;
    char pad254[0x2e0 - 0x254];
    unsigned short w2e0;
    char pad2e2[2];
    unsigned short w2e4;
};

extern int __fastcall fn_44d520(struct Obj44d730 *obj, int param, int flag);
extern int __fastcall fn_449170(struct Obj44d730 *obj);
extern void __fastcall fn_44d650(struct Obj44d730 *obj);
extern void __fastcall fn_44d580(struct Obj44d730 *obj, int a, int b, int c, int d);

void __fastcall t_44d730(struct Obj44d730 *obj)
{
    if (!(obj->flags250 & 0x100))
        return;
    if (*g_004b5c58 & 0x100000)
        return;
    if (!fn_44d520(obj, *(short *)(g_004c6560 + 0x2bc), 0))
        return;
    obj->flags250 &= ~0x1100u;
    if (!fn_449170(obj))
        return;
    fn_44d650(obj);
    fn_44d580(obj, (unsigned short)obj->w2e0, 0x40, (unsigned short)obj->w2e4, 0x80);
}
