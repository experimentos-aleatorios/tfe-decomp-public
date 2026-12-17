/*
 * probes/r_412500/cand.c -- Clean C reconstruction of 0x00412500 (240 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00412500..0x004125f0 (TU 2, 240 B code).
 * - Semantics: Looks up an object by index, resets/updates its render state
 *   fields (position deltas, color), computes a time-based delta into field_18,
 *   calls a helper, then dispatches to fn_447450 with different flag based on
 *   the stack bool parameter. Restores field_20 after the call.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct SubObj SubObj;

struct SubObj {
    char pad0[4];
    SubObj *field4;        /* +0x04 */
    char pad8[4];
    SubObj *fieldC;        /* +0x0C */
    short f10;             /* +0x10 */
    short f12;             /* +0x12 */
    short f14;             /* +0x14 */
    char pad16[0x2A];
    short field40;         /* +0x40 */
    short field42;         /* +0x42 */
    short field44;         /* +0x44 */
};

typedef struct Obj {
    char pad0[4];
    SubObj *field4;        /* +0x04 */
    char pad8[0x10];
    short field18;         /* +0x18 */
    char pad1A[6];
    int field20;           /* +0x20 */
} Obj;

extern short g_00a690a0[];
extern Obj *g_00a312e4[];
extern int g_004c6540;
extern int g_00a68ff8;
extern char g_00a6912c[];
extern int g_00a2d7d4;

extern void __fastcall fn_44e840(SubObj *a, void *b);
extern void __fastcall fn_447450(Obj *obj, SubObj *sub, int a, int b, int c);

void __fastcall t_412500(short index, short param2, int flag)
{
    Obj *obj;
    SubObj *nested;
    int saved;

    obj = g_00a312e4[(unsigned short)g_00a690a0[index]];
    if (obj == 0) {
        return;
    }

    obj->field4->f10 = 0;
    obj->field4->f12 = 0;
    obj->field4->f14 = param2;

    nested = obj->field4->field4;
    obj->field4->field40 = (short)0xC000;
    if (nested != 0) {
        obj->field4->field42 = (short)0xC000;
        obj->field4->field44 = 0x0C00;
        nested->field40 = obj->field18;
        if (nested->fieldC != 0) {
            nested->fieldC->field40 = obj->field18;
        }
    } else {
        obj->field4->field42 = (short)0xC000;
        obj->field4->field44 = obj->field18;
    }

    obj->field18 = (short)(obj->field18 + (short)((g_004c6540 - g_00a68ff8) << 8));
    fn_44e840(obj->field4, g_00a6912c);

    saved = obj->field20;
    obj->field20 = 0x808080;
    if ((char)flag) {
        fn_447450(obj, obj->field4, g_00a2d7d4, 2, 3);
    } else {
        fn_447450(obj, obj->field4, g_00a2d7d4, 0, 3);
    }
    obj->field20 = saved;
}
