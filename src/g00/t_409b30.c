/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00409b30..0x00409b86 (86 B code / 96 B span, TU 0, GAME).
 * Semantics: If object state byte at +0x309 differs from +0x308, sync +0x308,
 * clear flags at +0x302/+0x303, call fn_410f60(obj, 0) and fn_409ca0(obj, f309).
 * Then call fn_4095f0(obj, g_004c6540, 0) and return g_004c6540.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Mid_410f60 Mid_410f60;
typedef struct Entry_410f60 Entry_410f60;

typedef struct Outer_410f60 {
    unsigned char pad[0x20];
    Mid_410f60 *mid;
    Entry_410f60 *slots[16];
} Outer_410f60;

typedef struct Obj {
    unsigned char pad0[0x302];
    unsigned char f302;
    unsigned char f303;
    unsigned char pad304[4];
    unsigned char f308;
    unsigned char f309;
} Obj;

extern int g_004c6540;
extern void __fastcall fn_4095f0(Obj *p, int a2, int a3);
extern void __fastcall fn_409ca0(Obj *p, int idx);
extern void __fastcall fn_410f60(Outer_410f60 *a, int idx);

int __fastcall t_409b30(Obj *p)
{
    int v = g_004c6540;
    unsigned char f309 = p->f309;
    if (p->f308 != f309) {
        p->f308 = f309;
        p->f303 = 0;
        p->f302 = 0;
        fn_410f60((Outer_410f60 *)p, 0);
        fn_409ca0(p, p->f309);
    }
    fn_4095f0(p, v, 0);
    return v;
}
