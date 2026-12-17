/*
 * PORT NOTES (0x004341d0, 529 B code / 544 B span, TU 16):
 * - Object update / timed state transition routine (__fastcall void t_4341d0(struct Obj4341d0 *obj)).
 * - Calls fn_449170(obj) first; if zero, calls fn_44bde0(obj), triggers fn_42e740 with
 *   g_00a37c8e or g_00a37c92 based on obj->f24c bit 0x20000000 (setting obj->f248 |= 0x80000
 *   when set), and calls fn_44d2b0(obj).
 * - Otherwise checks cooldown timers against g_004c6538 - obj->f280 (0xfa0 when 0x20000000 is set;
 *   or probes fn_433a50 when 0x8000 is clear, updating obj->f280 = g_004c6538 + 0x7d0 on NULL or
 *   calling fn_424b60 when sub->f46 != 1 and sub->f3c[6] != 0; or checking >= 0 and >= 0x3e8).
 * - Key MSVC 5.0 /Gr /O2 codegen idioms:
 *   1. Avoid declaring a local `unsigned char` for sub->f46; writing `sub->f46` twice lets MSVC
 *      CSE it in %cl without spilling to stack (zero stack frame).
 *   2. Using explicit `if (obj->f24c & 0x1000000) fn_42e740(...); else fn_42e740(...);` instead
 *      of `?:` lets MSVC hoist common args (push 0; push 2; mov $0x2666, %edx) and tail-merge.
 */

extern int g_004c6538;
extern short g_00a37c8e;
extern short g_00a37c92;

struct Obj4341d0 {
    unsigned char pad0[0x248];
    unsigned int f248;
    unsigned int f24c;
    unsigned char pad250[0x30];
    int f280;
    unsigned char pad284[0x76];
    unsigned char f2fa;
    unsigned char pad2fb[0x9];
    unsigned char f304;
    unsigned char f305;
};

struct Sub2 {
    unsigned char pad0[0x3c];
    short *f3c;
    unsigned char pad40[0x6];
    unsigned char f46;
};

extern int __fastcall fn_449170(struct Obj4341d0 *obj);
extern void __fastcall fn_44bde0(struct Obj4341d0 *obj);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);
extern void __fastcall fn_44d2b0(struct Obj4341d0 *obj);
extern struct Sub2 * __fastcall fn_433a50(struct Obj4341d0 *obj, unsigned char a, int b, int c);
extern void __fastcall fn_424b60(struct Obj4341d0 *obj, int a, int b, int c);
extern void __fastcall fn_409ca0(struct Obj4341d0 *obj, int a);
extern int __fastcall fn_433f00(struct Obj4341d0 *obj);

void __fastcall t_4341d0(struct Obj4341d0 *obj) {
    struct Sub2 *sub;

    if (fn_449170(obj) == 0) {
        fn_44bde0(obj);
        if (obj->f24c & 0x20000000) {
            fn_42e740(g_00a37c8e, 0x2666, 2, 0);
            obj->f248 |= 0x80000;
            fn_44d2b0(obj);
        } else {
            fn_42e740(g_00a37c92, 0x2666, 2, 0);
            fn_44d2b0(obj);
        }
        return;
    }

    if (obj->f24c & 0x20000000) {
        if (g_004c6538 - obj->f280 < 0xfa0) {
            return;
        }
    } else {
        if (!(obj->f24c & 0x8000)) {
            sub = fn_433a50(obj, obj->f2fa, (int)0xffff8000, (int)0xffff9f00);
            if (sub != 0) {
                if (sub->f46 != 1 && sub->f3c != 0 && sub->f3c[6] != 0) {
                    fn_424b60(obj, 0x1f, 0x808080, sub->f46 - 1);
                }
                return;
            }
            obj->f24c |= 0x8000;
            obj->f280 = g_004c6538 + 0x7d0;
            return;
        }
        if (g_004c6538 - obj->f280 < 0) {
            return;
        }
        if (obj->f305 != 0x10 && obj->f305 != 0x11 && obj->f305 != 0x13 && obj->f304 != 0) {
            fn_409ca0(obj, 0);
        }
        if (g_004c6538 - obj->f280 < 0x3e8) {
            return;
        }
    }

    if (!(obj->f248 & 0x2000000)) {
        if (obj->f305 != 0x10 && obj->f305 != 0x11 && obj->f305 != 0x13 && obj->f304 != 0) {
            fn_409ca0(obj, 0);
        }
        if (!(obj->f24c & 0x200000)) {
            obj->f24c |= 0x200000;
            if (obj->f24c & 0x1000000) {
                fn_42e740(g_00a37c92, 0x2666, 2, 0);
            } else {
                fn_42e740(g_00a37c8e, 0x2666, 2, 0);
            }
        }
    } else {
        obj->f24c |= 0x200000;
        if (obj->f24c & 0x1000000) {
            fn_42e740(g_00a37c92, 0x2666, 2, 0);
        } else {
            fn_42e740(g_00a37c8e, 0x2666, 2, 0);
        }
    }

    if (fn_433f00(obj) == 0) {
        if (obj->f24c & 0x20000000) {
            obj->f248 |= 0x80000;
        }
        fn_44d2b0(obj);
    }
}
