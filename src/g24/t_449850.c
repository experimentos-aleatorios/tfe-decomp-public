/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00449850..0x00449d10 (TU 24, GAME).
 * Per-tick entity pass over the 40-slot table g_00a30b5c: clears the
 * per-tick flag bits, derives tile coordinates, runs proximity/visibility
 * gates, dispatches AI/update helpers, then files each entity into the
 * kept / assigned / removed tables.
 * Loop: 40 entity slots at g_00a30b5c, one pass per tick.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

#include <stdlib.h>
#pragma intrinsic(abs)

typedef struct AnimInfo {
    unsigned int field0;
    unsigned int flags4;
    unsigned char pad8[0x1c];
} AnimInfo;

typedef struct Entity {
    unsigned char pad000[0x28];
    int field28;
    unsigned char pad02c[0x1d4];
    int field200;
    int field204;
    int field208;
    unsigned char pad20c[0x38];
    int field244;
    unsigned int flags248;
    unsigned int flags24c;
    unsigned int flags250;
    int field254;
    unsigned char pad258[0x28];
    int field280;
    unsigned char pad284[0x10];
    unsigned int field294;
    unsigned char pad298[0x24];
    short field2bc;
    unsigned char pad2be[0x2c];
    unsigned char field2ea;
    unsigned char field2eb;
    unsigned char pad2ec[0x19];
    unsigned char field305;
    unsigned char pad306[0x03];
    unsigned char field309;
} Entity;

extern int g_004c651c;
extern int g_004c6520;
extern int g_004c6524;
extern int g_004c6538;
extern Entity *g_004c6560;
extern int g_00a2f0c0;
extern int g_00a2f0c4;
extern short g_00a5c660;
extern short g_00a5c664;
extern int g_00a5c760;
extern int g_00a5c768;
extern short g_00a37c40;
extern AnimInfo *g_00a2fa00;
extern Entity *g_00a2d5a0[];
extern Entity *g_00a2d660[];
extern Entity *g_00a2d720[];
extern Entity *g_00a30b5c[];

extern void __fastcall fn_409bc0(Entity *obj);
extern int  __fastcall fn_4104b0(Entity *self, int idx);
extern void __fastcall fn_410940(Entity *o, int handle);
extern void __fastcall fn_410d20(Entity *o);
extern void __fastcall fn_410d50(Entity *o);
extern void __fastcall fn_424b60(short *vec, int type, int a, int b);
extern void __fastcall fn_42e740(int slot, int a, int b, Entity *c);
extern int  __fastcall fn_42f060(Entity *a, Entity *b);
extern void __fastcall fn_433f00(Entity *o);
extern void __fastcall fn_4341d0(Entity *o);
extern void __fastcall fn_449090(Entity *o);
extern int  __fastcall fn_449170(Entity *o);
extern int  __fastcall fn_449680(Entity *o);
extern void __fastcall fn_4496e0(Entity *o);
extern void __fastcall fn_44a4c0(Entity *o);
extern void __fastcall fn_44af60(Entity *o);
extern int  __fastcall fn_44b1a0(int *p);
extern void __fastcall fn_44b240(Entity *o);
extern void __fastcall fn_44bde0(Entity *o);
extern int  __fastcall fn_44bf60(Entity *o, int arg);
extern void __fastcall fn_44d2b0(Entity *o);
extern void __fastcall fn_44d3f0(Entity *o);
extern void __fastcall fn_44d730(Entity *o);

void t_449850(void)
{
    unsigned int f248;
    int ty;
    Entity **pp;
    Entity *s;
    int tx;
    int keep;
    int handle;

    g_004c6520 = 0;
    g_004c6524 = 0;
    g_004c651c = 0;

    for (pp = g_00a30b5c; (int)pp < (int)(g_00a30b5c + 40); pp++) {
        s = *pp;
        if (s == 0)
            continue;
        s->flags248 &= ~0x40000u;
        f248 = s->flags248;
        s->flags24c &= ~0x800800u;
        s->flags250 &= ~0x2000000u;
        {
            tx = s->field200 >> 17;
            s->field2ea = tx;
            ty = s->field208 >> 17;
            s->field2eb = ty;

            if (f248 & 0x80000) {
                if (abs(tx - g_00a2f0c0) < 5 && abs(ty - g_00a2f0c4) < 5) {
                    int d = (g_00a5c660 - (s->field200 >> 8)) * g_00a5c760 -
                            ((s->field208 >> 8) + g_00a5c664) * g_00a5c768;
                    if (d >= 0 && d <= 0x160000)
                        fn_44af60(s);
                }
                if ((f248 & 0x2000000) && fn_449680(s)) {
                    if (s->field280 == 0)
                        s->field280 = g_004c6538 + 0x78;
                    if (g_004c6538 > s->field280 && !(s->flags24c & 0x8000)) {
                        short v[4];
                        s->flags24c |= 0x8000;
                        v[0] = (short)-(s->field200 >> 8);
                        v[1] = (short)(s->field204 >> 4);
                        v[2] = (short)(s->field208 >> 8);
                        fn_424b60(v, 0x25, s->field254, 0);
                        v[3] = 4;
                        fn_424b60(v, 7, s->field254, 0);
                        fn_424b60(v, 0x1a, s->field254, 0);
                        fn_42e740(g_00a37c40, 0x2666, 0, s);
                        fn_433f00(s);
                        fn_44d2b0(s);
                    }
                }
            }
        }

        if ((s->flags250 & 0x1020) && !(f248 & 0x10780000)) {
            if (!(s->flags24c & 0x21000000)) {
                fn_44d730(s);
                if (s->flags250 & 0x1000) {
                    fn_449090(s);
                    continue;
                }
            }
        }

        if (f248 & 0x4000000) {
            if (fn_449170(s) == 0) {
                fn_44bde0(s);
                continue;
            }
            fn_4496e0(s);
        }

        if (f248 & 0x10000000) {
            fn_449090(s);
            fn_44d2b0(s);
            continue;
        }

        if (!(s->flags248 & 0x20000000)) {
            if (abs(tx - g_00a2f0c0) >= 5 || abs(ty - g_00a2f0c4) >= 5) {
                if (s->flags24c & 0x21000000)
                    fn_4341d0(s);
                if ((s->field309 == 0 && s->field305 < 0x10) ||
                    (s->field294 & 0x10))
                    goto remove;
            }
            if (fn_42f060(s, g_004c6560) > 0x790000) {
                if (s->flags24c & 0x21000000)
                    fn_4341d0(s);
                if ((s->field309 == 0 && s->field305 < 0x10) ||
                    (s->field294 & 0x10))
                    goto remove;
            }
            if (!(s->flags248 & 0x2000000) && !(s->flags24c & 0x21000000) &&
                !(s->flags250 & 0x2000))
                g_00a2d5a0[g_004c6520++] = s;
        }

        if ((g_00a2fa00[s->field2bc].flags4 & 0x20000000) &&
            fn_44b1a0(&s->field200) == 0) {
            s->field244 = fn_44bf60(s, 1);
            s->flags250 |= 0x2000000;
        } else {
            s->flags250 &= ~0x2000000;
        }

        if (f248 & 0x2000000) {
            if (fn_449170(s) == 0) {
                fn_44bde0(s);
                continue;
            }
        } else {
            if ((s->flags248 & 8) && !(s->field294 & 0x2000000))
                fn_410d50(s);
            if (fn_449170(s) == 0) {
                fn_44bde0(s);
                continue;
            }
            if (!(s->field294 & 0x2000000))
                fn_409bc0(s);
            handle = fn_4104b0(s, 0);
            if (s->field28)
                fn_4104b0(s, 1);
            fn_44b240(s);
            fn_410940(s, handle);
        }

        fn_44a4c0(s);
        keep = f248 & 0x2000000;
        if (keep) {
            fn_44bde0(s);
            g_00a2d720[g_004c6524++] = s;
        } else {
            g_00a2d660[g_004c651c++] = s;
            s->flags248 |= 0x40000;
        }
        continue;
    remove:
        fn_410d20(s);
        fn_449090(s);
        fn_44d3f0(s);
    }
}
