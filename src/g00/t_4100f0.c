#include <windows.h>
#include <stdlib.h>
/* PORT NOTES:
 * Target: PC.EXE VA 0x004100f0..0x004104b0 (948 B code / 960 B span, TU 0 GAME).
 * MSVC 5.0 SP3 (/nologo /Gr /O2 /c).
 * Per-frame update of a scroll object: advances animation time scaled by
 * info->speed (per-100 arithmetic), handles wrap-around and directional
 * movement / bounds checks, and probes the terrain via fn_4412f0 -> fn_40fd90.
 */
#pragma intrinsic(abs)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Info {
    u8 pad00[2];
    u8 count;              /* +0x02 */
    u8 pad03[2];
    u8 speed;              /* +0x05 */
    u8 pad06[2];
    u8 flags;              /* +0x08 */
    u8 pad09[3];
    unsigned short *vals;  /* +0x0c */
} Info;

typedef struct List {
    u8 pad00[4];
    Info *info;            /* +0x04 */
    int field08;           /* +0x08 */
    u8 pad0c[4];
    int field10;           /* +0x10 */
    u8 pad14[8];
    short field1c;         /* +0x1c */
} List;

typedef struct Node {
    u8 pad00[8];
    List *list;            /* +0x08 */
    u8 pad0c[1];
    u8 field0d;            /* +0x0d */
    u8 pad0e[0x1c];
    short field2a;         /* +0x2a */
} Node;

typedef struct Obj {
    Node *node;            /* +0x00 */
    u8 pad04[8];
    short field0c;         /* +0x0c */
    short field0e;         /* +0x0e */
    short field10;         /* +0x10 */
    u8 pad12[0x0e];
    int field20;           /* +0x20 */
    u8 field24;            /* +0x24 */
    u8 pad25[3];
    u32 flags;             /* +0x28 */
    u8 field2c;            /* +0x2c */
    u8 field2d;            /* +0x2d */
    u8 field2e;            /* +0x2e */
    u8 field2f;            /* +0x2f */
} Obj;

typedef struct Param {
    u32 flags;             /* +0x00 */
    int field4;            /* +0x04 */
    short field8;          /* +0x08 */
    short fieldA;          /* +0x0a */
    unsigned short fieldC; /* +0x0c */
    unsigned short fieldE; /* +0x0e */
} Param;

extern int g_00a362a8[];
extern void __fastcall fn_40d850(Obj *obj, int val);
extern void __fastcall fn_40fc40(Obj *obj, int val);
extern void __fastcall fn_40fd90(Obj *obj, Info *info, short val);
extern void __fastcall fn_40feb0(Obj *obj, int val);
extern int __fastcall fn_4412f0(int obj, int x, int y, Param *p);

void __fastcall t_4100f0(Obj *obj, int param)
{
    List *list;
    Info *info;
    int pos, max, da, db;

    list = obj->node->list;
    info = list->info;
    if (info == 0)
        return;

    if ((obj->flags & 0x1000000) && (info->flags & 0x20)) {
        fn_40fc40(obj, info->vals[info->count - 1] - 1);
        return;
    }

    max = info->vals[info->count - 1];
    pos = (param - list->field08) / 100 * info->speed
        + (param - list->field08) % 100 * info->speed / 100
        - ((list->field10 - list->field08) / 100 * info->speed
        + (list->field10 - list->field08) % 100 * info->speed / 100) / max * max;

    list->field10 = param;

    if (pos >= info->vals[info->count - 1]) {
        obj->flags |= 0x1000000;
        if (list->info->flags & 0x20) {
            fn_40d850(obj, info->vals[info->count - 1] - 1);
            fn_40fc40(obj, info->vals[info->count - 1] - 1);
            return;
        }
    }

    while (pos >= info->vals[info->count - 1]) {
        fn_40d850(obj, info->vals[info->count - 1]);
        pos -= info->vals[info->count - 1];
        list->field1c = 0;
    }

    fn_40d850(obj, pos);
    fn_40fc40(obj, pos);

    if (obj->node->field0d != 0) {
        obj->field2d = 0;
        if (obj->node->field0d == 1)
            obj->field10 += obj->node->field2a;
        if (obj->node->field0d == 2)
            obj->field0c += obj->node->field2a;
        if (obj->node->field0d == 3) {
            obj->field0e -= obj->node->field2a;
            if (abs(obj->field0e) > 0x384)
                obj->field2c &= 0xfe;
        }
        if (obj->node->field0d == 4)
            fn_40feb0(obj, 0);
        if (obj->node->field0d == 5)
            fn_40feb0(obj, 1);

        if (obj->field0c < 0x200 || obj->field0c >= 0x7e00 ||
            obj->field10 < 0x200 || obj->field10 >= 0x7e00) {
            obj->field2c &= 0xfe;
            return;
        }

        obj->field2e = obj->field0c / 512;
        obj->field2f = obj->field10 / 512;

        if (obj->field24 & 0x30) {
            Param p;
            if (fn_4412f0(0, obj->field0c, obj->field10, &p)) {
                da = 0x186a0;
                db = 0x186a0;
                if (p.flags & 0x4000)
                    db = abs(obj->field0e + p.field8);
                if (p.flags & 0x1000)
                    da = abs(obj->field0e + p.fieldA);
                if (da <= 0x60) {
                    obj->field20 = g_00a362a8[(u16)p.fieldE];
                    obj->field0e -= (obj->field0e + p.fieldA) / 2;
                } else if (db <= 0x60) {
                    obj->field20 = g_00a362a8[(u16)p.fieldC];
                    obj->field0e -= (obj->field0e + p.field8) / 2;
                }
            }
            fn_40fd90(obj, info, p.field4);
            return;
        }
        {
            Param p;
            if (fn_4412f0(0, obj->field0c, obj->field10, &p))
                fn_40fd90(obj, info, p.field4);
            return;
        }
    }

    {
        Param p;
        if (fn_4412f0(0, obj->field0c, obj->field10, &p))
            fn_40fd90(obj, info, p.field4);
    }
}
