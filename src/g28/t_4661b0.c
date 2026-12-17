/*
 * probes/r_4661b0/READABLE.c -- Clean C reconstruction of 0x004661b0 (64 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004661b0..0x004661f0 (TU 28, 64 B).
 * - Semantics: Cleanup/destructor for an object. If the object and its
 *   vptr/type field at +0x00 are non-null, and the field equals the
 *   sentinel g_00a86160, calls fn_45d840 with the handle at +0x5b0.
 *   Clears +0x5b0, then if the field is not g_00a86160 calls fn_45c900
 *   with it. Finally clears the field to NULL.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Obj4661b0 {
    void *field0;               /* +0x000 */
    char pad4[0x5ac];           /* +0x004..+0x5af */
    void *field5b0;             /* +0x5b0 */
} Obj4661b0;

extern unsigned char g_00a86160[];
extern void __fastcall fn_45d840(void *p);
extern void __fastcall fn_45c900(void *p);

void __fastcall t_4661b0(Obj4661b0 *obj)
{
    if (obj == 0)
        return;
    if (obj->field0 == 0)
        return;

    if (obj->field0 == g_00a86160)
        fn_45d840(obj->field5b0);

    {
        void *v = obj->field0;
        obj->field5b0 = 0;
        if (v != g_00a86160)
            fn_45c900(v);
    }

    obj->field0 = 0;
}
