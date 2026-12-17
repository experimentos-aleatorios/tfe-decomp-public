/*
 * PORT NOTES:
 * - PC.EXE @ 0x00451270 (297 B code / 304 B span, TU 26, __fastcall).
 * - Builds two 16-bit 3D vectors `v1` and `v2` from actor/object fields:
 *   `v1 = (-f14, (f38 >> 2) + f16 - f26 - 16, f18)` and `v2 = (-f24, 0, f28)`.
 *   `v1.y -= 16` as a separate compound assignment matches MSVC's 16-bit `add ax, 0xfff0`
 *   and register allocation throughout the rest of the function.
 * - Calls `fn_41d200(obj->f08, &v1, &v2, 0x32, 0x28000, 0x640)`.
 * - If non-zero and `obj->f00 == 9`, calls `fn_450b20(obj)` and, if non-zero,
 *   forwards packed coords to `fn_418ae0`.
 * - Else if return value is 2, halves `v2.x` (negated into `f24`) and `v2.z`
 *   (into `f28`), triggers sound `fn_42e740(g_00a37c66, 0x2666, 3, obj)` when
 *   `(f24 | f28) != 0` (otherwise clears `f26`), and zeroes `f24..f28` if
 *   `abs(v1.y - f16) < 8`.
 */

#include <stdlib.h>

struct Vec3s {
    short x;
    short y;
    short z;
};

struct S_451270 {
    short f00;
    short pad02[3];
    void *f08;
    short pad0c[4];
    short f14;
    short f16;
    short f18;
    short pad1a[5];
    short f24;
    short f26;
    short f28;
    short pad2a[7];
    short f38;
};

extern int __fastcall fn_41d200(void *a, struct Vec3s *v1, struct Vec3s *v2, int c, int d, int e);
extern int __fastcall fn_450b20(struct S_451270 *obj);
extern void __fastcall fn_418ae0(void *obj, int flags, int extra);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);

extern short g_00a37c66;

void __fastcall t_451270(struct S_451270 *obj)
{
    struct Vec3s v2;
    struct Vec3s v1;
    int ret;

    v1.x = -obj->f14;
    v1.z = obj->f18;
    v1.y = (obj->f38 >> 2) + obj->f16 - obj->f26;
    v1.y -= 16;

    v2.x = -obj->f24;
    v2.y = 0;
    v2.z = obj->f28;

    ret = fn_41d200(obj->f08, &v1, &v2, 0x32, 0x28000, 0x640);
    if (ret == 0) {
        return;
    }

    if (obj->f00 == 9) {
        int ret2 = fn_450b20(obj);
        if (ret2 != 0) {
            fn_418ae0((void *)((ret2 << 16) + 0x100), (obj->f16 << 16) + 0x100, (obj->f14 << 16) + obj->f18);
        }
    } else if (ret == 2) {
        obj->f24 = (short)(-(v2.x / 2));
        obj->f28 = (short)(v2.z / 2);
        if (obj->f24 | obj->f28) {
            fn_42e740(g_00a37c66, 0x2666, 3, (int)obj);
        } else {
            obj->f26 = 0;
        }

        if (abs(v1.y - obj->f16) < 8) {
            obj->f24 = 0;
            obj->f26 = 0;
            obj->f28 = 0;
        }
    }
}
