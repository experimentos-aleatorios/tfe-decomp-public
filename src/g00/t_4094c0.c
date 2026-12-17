#include <stddef.h>

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Obj {
    char pad0[0x1e8];
    int f1e8;
    int f1ec;
    int f1f0;
    char pad1f4[0x248 - 0x1f4];
    u32 f248;
    char pad24c[0x302 - 0x24c];
    u8 f302;
    u8 f303;
    u8 f304;
    u8 f305;
    u8 f306;
} Obj;

extern int g_004c6540;
extern void __fastcall fn_40a2e0(Obj *obj);
extern void __fastcall fn_410f60(Obj *obj, int idx);
extern void __fastcall fn_409ca0(Obj *obj, int arg);
extern void __fastcall fn_4095f0(Obj *obj, int a2, int a3);

int __fastcall t_4094c0(Obj *obj)
{
    int ret = g_004c6540;
    int mode = obj->f305;

    if (obj->f306 != mode) {
        if (!(obj->f248 & 0x4000)) {
            u8 f304 = obj->f304;
            if (f304 != 0x0d && f304 != 0x0e && f304 != 0x1b &&
                f304 != 0x1c && f304 != 0x1d) {
                fn_40a2e0(obj);
                obj->f1e8 = obj->f1f0;
            }
        }
        obj->f306 = (u8)mode;
        obj->f303 = 0;
        obj->f302 = 0;
        fn_410f60(obj, 0);
        fn_409ca0(obj, mode);
        return ret;
    }

    if ((obj->f248 & 1) && obj->f305 == 0x14) {
        u8 st = obj->f302;
        if (st != 0) {
            if (st == 1 && obj->f304 != 0x20) {
                fn_409ca0(obj, 0x20);
            }
            if (obj->f302 == 2 && obj->f304 != 0x21) {
                fn_409ca0(obj, 0x21);
                fn_4095f0(obj, ret, 1);
                return ret;
            }
        } else {
            u8 f304 = obj->f304;
            if (f304 == 0x20 || f304 == 0x21) {
                fn_409ca0(obj, 0x14);
                obj->f305 = 0x14;
                return ret;
            }
        }
    }

    fn_4095f0(obj, ret, 1);
    return ret;
}
