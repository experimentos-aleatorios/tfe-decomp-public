/*
 * probes/r_409bc0/cand.c -- Clean C reconstruction of 0x00409bc0 (223 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00409bc0..0x00409c9f (224 B span, TU 0).
 * - Semantics: Per-frame/player state update. If object active (f24),
 *   propagates animation/weapon state bytes when flags set, dispatches to
 *   movement/action helpers based on state at 0x309/0x305, stores result
 *   to 0x268, then handles post-action cleanup/flag clearing.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj409bc0 {
    unsigned char pad00[0x24];
    int f24;                        /* 0x24 */
    unsigned char pad28[0x240];     /* 0x28..0x267 */
    int f268;                       /* 0x268 */
    unsigned char pad26C[0x28];     /* 0x26C..0x293 */
    unsigned int f294;              /* 0x294 */
    unsigned int f298;              /* 0x298 */
    unsigned char pad29C[0x66];     /* 0x29C..0x301 */
    unsigned char f302;             /* 0x302 */
    unsigned char f303;             /* 0x303 */
    unsigned char pad304;           /* 0x304 */
    unsigned char f305;             /* 0x305 */
    unsigned char f306;             /* 0x306 */
    unsigned char pad307;           /* 0x307 */
    unsigned char f308;             /* 0x308 */
    unsigned char f309;             /* 0x309 */
    unsigned char f30A;             /* 0x30A */
    unsigned char f30B;             /* 0x30B */
} Obj409bc0;

extern int  __fastcall fn_409200(Obj409bc0 *obj);
extern int  __fastcall fn_4094c0(Obj409bc0 *obj);
extern int  __fastcall fn_409b30(Obj409bc0 *obj);
extern void __fastcall fn_409b90(Obj409bc0 *obj);
extern void __fastcall fn_40bb70(Obj409bc0 *obj);
extern int  __fastcall fn_42f7e0(Obj409bc0 *obj);

void __fastcall t_409bc0(Obj409bc0 *obj)
{
    if (obj->f24 == 0)
        return;

    if (obj->f294 & 8) {
        obj->f302 = obj->f303;
        obj->f305 = obj->f306;
        obj->f309 = obj->f308;
    }

    if (obj->f30A != 0 && obj->f30B != 0x7F && (obj->f298 & 8))
        obj->f30A = obj->f30B;

    if (obj->f309 != 0x7F && obj->f309 != 0) {
        fn_40bb70(obj);
        obj->f268 = fn_409b30(obj);
    } else {
        if (obj->f305 == 0)
            obj->f268 = fn_409200(obj);
        else
            obj->f268 = fn_4094c0(obj);
    }

    if (obj->f30A == 0x7F)
        return;

    if (obj->f30A != 0) {
        fn_409b90(obj);
        return;
    }

    if (fn_42f7e0(obj) != 0 || obj->f305 == 1 || obj->f305 == 4 || obj->f305 == 0) {
        obj->f298 = obj->f294 & ~8u;
    }
}
