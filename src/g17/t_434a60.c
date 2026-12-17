/*
 * probes/r_434a60/READABLE.c -- Clean C reconstruction of 0x00434a60 (39 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00434a60..0x00434a90 (TU 17, GAME).
 * - Semantics: Fastcall method on an object (ecx=this). If byte at +0x309 is 1,
 *   or flag bit 0x8 at +0x294 is set, return early. Otherwise call fn_434830();
 *   if it returns non-zero, call fn_434930(this).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj434a60 {
    unsigned char pad0[0x294];
    unsigned char flags294;
    unsigned char pad295[0x309 - 0x295];
    unsigned char byte309;
} Obj434a60;

extern int __fastcall fn_434830(void);
extern void __fastcall fn_434930(Obj434a60 *obj);

void __fastcall t_434a60(Obj434a60 *obj)
{
    if (obj->byte309 == 1)
        return;
    if (obj->flags294 & 8)
        return;
    if (fn_434830())
        fn_434930(obj);
}
