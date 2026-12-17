/*
 * probes/r_493ad0/READABLE.c -- Clean C reconstruction of 0x00493ad0 (173 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00493ad0..0x00493b7d (TU 100, GAME).
 * - Semantics: Writes a fixed packet/header sequence into an object via three
 *   fastcall helpers: fn_493a40(this, 0xE0), fn_493a60(this, 0x10), then
 *   fn_493a00 for constants and selected object fields at +0xCC/+0xCE/+0xD0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Obj493ad0 {
    unsigned char pad0[0xCC];
    unsigned char bCC;
    unsigned char padCD;
    unsigned short wCE;
    unsigned short wD0;
} Obj493ad0;

extern void __fastcall fn_493a00(Obj493ad0 *obj, int value);
extern void __fastcall fn_493a40(Obj493ad0 *obj, int value);
extern void __fastcall fn_493a60(Obj493ad0 *obj, int value);

void __fastcall t_493ad0(Obj493ad0 *obj)
{
    fn_493a40(obj, 0xE0);
    fn_493a60(obj, 0x10);
    fn_493a00(obj, 0x4A);
    fn_493a00(obj, 0x46);
    fn_493a00(obj, 0x49);
    fn_493a00(obj, 0x46);
    fn_493a00(obj, 0);
    fn_493a00(obj, 1);
    fn_493a00(obj, 1);
    fn_493a00(obj, (int)obj->bCC);
    fn_493a60(obj, (int)obj->wCE);
    fn_493a60(obj, (int)obj->wD0);
    fn_493a00(obj, 0);
    fn_493a00(obj, 0);
}
