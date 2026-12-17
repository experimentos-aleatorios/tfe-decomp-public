/*
 * probes/r_410d50/READABLE.c -- Clean C reconstruction of 0x00410d50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410d50..0x00410e4f (255 B code / 256 B span, TU 0).
 * - Semantics: Given a non-NULL object, advances 8 timer/offset fields by
 *   (g_004c6538 - obj->field_288), advances field_268 by (delta*60)/1000
 *   using MSVC signed magic division, and clears bit 3 of field_248.
 * - Inputs: ecx = object pointer (fastcall this).
 * - Globals: g_004c6538 (current time/tick counter).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj410d50 {
    char pad0[0x248];
    unsigned int field_248;
    char pad24c[0x268 - 0x24c];
    int field_268;
    int field_26c;
    char pad270[0x27c - 0x270];
    int field_27c;
    char pad280[0x284 - 0x280];
    int field_284;
    int field_288;
    int field_28c;
    char pad290[0x324 - 0x290];
    int field_324;
    int field_328;
    char pad32c[0x334 - 0x32c];
    int field_334;
    int field_338;
} Obj410d50;

extern int g_004c6538;

void __fastcall t_410d50(Obj410d50 *obj)
{
    int base;
    int delta;
    int t;

    if (obj == 0) {
        return;
    }

    base = obj->field_288;

    delta = g_004c6538 - base;
    t = obj->field_324;
    t += delta;
    obj->field_324 = t;

    delta = g_004c6538 - base;
    t = obj->field_334;
    t += delta;
    obj->field_334 = t;

    delta = g_004c6538 - base;
    t = obj->field_328;
    t += delta;
    obj->field_328 = t;

    delta = g_004c6538 - base;
    t = obj->field_338;
    t += delta;
    obj->field_338 = t;

    delta = g_004c6538 - base;
    t = obj->field_28c;
    t += delta;
    obj->field_28c = t;

    delta = g_004c6538 - base;
    t = obj->field_26c;
    t += delta;
    obj->field_26c = t;

    delta = g_004c6538 - base;
    t = obj->field_27c;
    t += delta;
    obj->field_27c = t;

    delta = g_004c6538 - base;
    t = obj->field_284;
    t += delta;
    obj->field_284 = t;

    delta = g_004c6538 - base;
    obj->field_268 += (delta * 60) / 1000;
    obj->field_248 &= ~8u;
}