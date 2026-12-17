/*
 * probes/r_45d840/READABLE.c -- Clean C reconstruction of 0x0045d840
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d840..0x0045d882 (TU 27, 66 B code / 80 B span).
 * - Semantics: Conditionally destroys/frees an object. If null, returns.
 *   If field_10 <= 8, calls fn_462e10() then decrements g_00a86728 and
 *   frees the object via fn_45ee00. If field_10 > 8, frees field_0c buffer
 *   via fn_45ee00 first, then decrements g_00a86728 and frees the object.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN.
 */

typedef struct Obj45d840 {
    unsigned char pad0[0x0c];
    void *field_0c;
    unsigned int field_10;
} Obj45d840;

extern int g_00a86728;
extern void __fastcall fn_45ee00(void *p);
extern void __fastcall fn_462e10(void);

void __fastcall t_45d840(Obj45d840 *obj)
{
    if (obj == 0) {
        return;
    }
    if (obj->field_10 <= 8) {
        fn_462e10();
        g_00a86728--;
        fn_45ee00(obj);
    } else {
        fn_45ee00(obj->field_0c);
        g_00a86728--;
        fn_45ee00(obj);
    }
}
