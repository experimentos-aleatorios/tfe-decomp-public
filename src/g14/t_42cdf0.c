/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042cdf0 (r_42cdf0), GAME / TU 14, 322 B code / 336 B span.
 * - Semantics: Checks g_004c6560 (global object pointer). If non-null and its sub-object
 *   at +0x1f8 is null, resets active mode g_00a366b8 to 0 (calling fn_42c140 first if it
 *   was non-zero) and returns. Otherwise computes mode = 2 if g_00a37238 > 0 (or 0),
 *   overriding to 1 if obj->f304 is 'R' or 'S'. When transitioning out of active mode
 *   calls fn_42c140; when transitioning into active mode from 0, calls fn_42c140,
 *   selects which 4 object fields (+0x8c/+0x94/+0x90/+0x98 vs +0x3c/+0xac/+0x40/+0xb0) to
 *   pass to fn_42c1c0 based on sub->f46 - 1 in {0x17, 0x18, 0x1a, 0x19}, and if
 *   obj->f304 is 'R' or 'S' also passes +0x8c/+0x94/+0x90/+0x98 to fn_42c1c0. Finally
 *   stores mode in g_00a366b8 and calls fn_42c230 if mode != 0.
 * - Globals: g_004c6560, g_00a366b8, g_00a37238.
 * - Callees: fn_42c140, fn_42c1c0, fn_42c230.
 * - Verification: 336/336 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct SubObj {
    unsigned char _p0[0x46];
    unsigned char f46;
} SubObj;

typedef struct Obj {
    unsigned char _p0[0x3c];
    void *f3c;
    void *f40;
    unsigned char _p1[0x8c - 0x44];
    void *f8c;
    void *f90;
    void *f94;
    void *f98;
    unsigned char _p2[0xac - 0x9c];
    void *fac;
    void *fb0;
    unsigned char _p3[0x1f8 - 0xb4];
    SubObj *f1f8;
    unsigned char _p4[0x304 - 0x1fc];
    unsigned char f304;
} Obj;

extern Obj *g_004c6560;
extern int g_00a366b8;
extern short g_00a37238;

extern void __fastcall fn_42c140(void);
extern void __fastcall fn_42c1c0(void *p);
extern void __fastcall fn_42c230(void);

void __fastcall t_42cdf0(void)
{
    Obj *obj;
    int mode;
    SubObj *sub;

    obj = g_004c6560;
    if (obj == 0) {
        return;
    }

    mode = 0;
    if (obj->f1f8 == 0) {
        if (g_00a366b8 != 0) {
            fn_42c140();
            g_00a366b8 = 0;
        }
        return;
    }

    if (g_00a37238 > 0) {
        mode = 2;
    }
    if (obj->f304 == 'R' || obj->f304 == 'S') {
        mode = 1;
    }

    if (mode == 0) {
        if (g_00a366b8 != 0) {
            fn_42c140();
        }
    } else if (g_00a366b8 == 0) {
        fn_42c140();
        sub = obj->f1f8;
        if (sub != 0) {
            int t = sub->f46 - 1;
            if (t == 0x17 || t == 0x18 || t == 0x1a || t == 0x19) {
                fn_42c1c0(obj->f8c);
                fn_42c1c0(obj->f94);
                fn_42c1c0(obj->f90);
                fn_42c1c0(obj->f98);
            } else {
                fn_42c1c0(obj->f3c);
                fn_42c1c0(obj->fac);
                fn_42c1c0(obj->f40);
                fn_42c1c0(obj->fb0);
            }
        }
        if (obj->f304 == 'R' || obj->f304 == 'S') {
            fn_42c1c0(obj->f8c);
            fn_42c1c0(obj->f94);
            fn_42c1c0(obj->f90);
            fn_42c1c0(obj->f98);
        }
    }

    g_00a366b8 = mode;
    if (mode != 0) {
        fn_42c230();
    }
}
