/*
 * probes/r_402880/cand.c -- Clean C reconstruction of 0x00402880
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00402880..0x004028d0 (77 B code, 80 B span)
 * - Semantics: looks up object by key (fn_402840); if found, calls fn_4574f0
 *   on obj+8 with (0, 0, arg2, arg3, obj->field2, obj->field4), then releases
 *   via fn_408fa0.
 * - Calling convention: __fastcall (ecx=key, edx=arg2, stack=arg3), ret 0x4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj02880 {
    unsigned char pad0[2];
    unsigned short f2;
    unsigned short f4;
    unsigned char pad6[2];
    unsigned char f8[1];
} Obj02880;

extern void *__fastcall fn_402840(int key);
extern void __fastcall fn_4574f0(void *dst, int zero, int z2, int x, int y, int w, int h);
extern void __fastcall fn_408fa0(void *p);

void __fastcall t_402880(int key, unsigned short arg2, unsigned short arg3)
{
    Obj02880 *obj;

    obj = (Obj02880 *)fn_402840(key);
    if (obj != 0) {
        fn_4574f0(obj->f8, 0, 0, arg2, arg3, obj->f2, obj->f4);
        fn_408fa0(obj);
    }
}
