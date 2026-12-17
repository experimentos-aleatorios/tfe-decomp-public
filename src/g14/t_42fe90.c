/*
 * PORT NOTES:
 * - Target: PC.EXE @ 0x0042fe90 (269 B code / 272 B span, GAME TU 14)
 * - Calling convention: __fastcall (ev in ECX, obj in EDX; arg2 on stack)
 * - Dispatches on ev->type (0xc, 0x1f, 0xa, 0x14):
 *   - 0xc: resets ev->field_3e = -1 and binds ev->obj = obj.
 *   - 0x1f: if arg2->field_46 != 0xd and arg2->sub3c->field_0c != 0, updates
 *     via fn_430790 and fn_424b60.
 *   - 0xa: updates via fn_430790 and, if ev->obj != NULL or ev->field_36 != g_00a365f2,
 *     iterates over 48 obj slots (skipping index 0xc and flagged 0x8000 entries)
 *     to invoke fn_424b60 on active slots.
 *   - 0x14: calls fn_438150(obj).
 * - Matched byte-for-byte on first compile with MSVC 5.0 SP3 /Gr /O2.
 */

typedef struct Sub3c {
    char pad0[0x0c];
    short field_0c;
} Sub3c;

typedef struct Arg2 {
    char pad0[0x3c];
    Sub3c *sub3c;
    char pad40[6];
    unsigned char field_46;
} Arg2;

typedef struct Obj {
    char pad0[0x30];
    Arg2 *slots[48];
    unsigned short flags[48];
} Obj;

typedef struct Struct42fe90 {
    short type;
    char pad2[6];
    Obj *obj;
    char padc[8];
    int field_14;
    char pad18[0x1e];
    short field_36;
    char pad38[6];
    short field_3e;
} Struct42fe90;

extern unsigned short g_00a365f2;
extern void __fastcall fn_430790(Obj *obj, int a1, int a2, int a3, void *a4);
extern void __fastcall fn_424b60(Obj *obj, int a1, int a2, int a3);
extern void __fastcall fn_438150(Obj *obj);

int __fastcall t_42fe90(Struct42fe90 *ev, Obj *obj, Arg2 *arg2)
{
    int i;

    if (!ev)
        return 0;

    if (ev->type == 0xc) {
        ev->field_3e = -1;
        ev->obj = obj;
    }

    if (ev->type == 0x1f) {
        if (arg2->field_46 != 0xd && arg2->sub3c && arg2->sub3c->field_0c != 0) {
            fn_430790(obj, 0, 0, 0x20, &ev->field_14);
            fn_424b60(obj, 0x1f, 0x808080, arg2->field_46 - 1);
        }
    }

    if (ev->type == 0xa) {
        fn_430790(obj, 0, 0, 0x20, &ev->field_14);
        if (ev->obj || ev->field_36 != g_00a365f2) {
            for (i = 0; i < 48; i++) {
                if (i != 0xc && !(obj->flags[i] & 0x8000)) {
                    Arg2 *s = obj->slots[i];
                    if (s && s->sub3c && s->sub3c->field_0c != 0) {
                        fn_424b60(obj, 0x1f, 0x808080, s->field_46 - 1);
                    }
                }
            }
        }
    }

    if (ev->type == 0x14) {
        fn_438150(obj);
    }

    return 1;
}
