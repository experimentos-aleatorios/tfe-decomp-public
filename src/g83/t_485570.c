/*
 * probes/r_485570/READABLE.c -- Clean C reconstruction of 0x00485570
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00485570..0x00485596 (38 B code, 48 B span, TU 83).
 * - Semantics: Given wrapper *ecx holding object pointer at +0x00 and int edx,
 *   dispatches to object's virtual callback at +0x08 based on edx and object
 *   state at +0x68/+0x6c. Negative edx: call if field_6c==0 or field_68>=3,
 *   then increment field_6c. Non-negative edx: call if field_68 >= edx.
 * - The virtual callback is invoked with the wrapper pointer in ecx (fastcall
 *   this), not the inner object, matching the observed `mov ecx, esi` reload
 *   before each call.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Wrap485570 Wrap485570;

typedef struct Obj485570 {
    char pad0[0x08];
    void (__fastcall *fn_08)(Wrap485570 *self);
    char pad0c[0x5c];
    int field_68;
    int field_6c;
} Obj485570;

struct Wrap485570 {
    Obj485570 *obj;
};

void __fastcall t_485570(Wrap485570 *w, int param)
{
    Obj485570 *obj = w->obj;
    if (param < 0) {
        if (obj->field_6c == 0 || obj->field_68 >= 3)
            obj->fn_08(w);
        obj->field_6c++;
    } else {
        if (obj->field_68 >= param)
            obj->fn_08(w);
    }
}
