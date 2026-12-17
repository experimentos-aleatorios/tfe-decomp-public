/*
 * probes/r_466250/READABLE.c -- Clean C reconstruction of 0x00466250 (39 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466250..0x00466277 (TU 28).
 * - Semantics: __fastcall method on Obj466250* (ECX=this, EDX=arg). Calls
 *   fn_4651a0(this->field_0, this->field_5b0, this, arg); returns 0 on failure.
 *   On success calls fn_465760(this) and returns 1 if nonzero, else 0.
 * - Calling convention note: fn_4651a0 is __fastcall with ECX=this->field_0,
 *   EDX=this->field_5b0, and stack args (this, arg), matching disassembly:
 *   push edx(arg); push esi(this); mov edx,[esi+5b0]; mov ecx,[esi]; call.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Obj466250 {
    void *field_0;               /* +0x000 */
    char pad4[0x5AC];            /* +0x004..+0x5AF */
    void *field_5b0;             /* +0x5B0 */
} Obj466250;

extern int __fastcall fn_4651a0(void *field0, void *field5b0, Obj466250 *self, void *arg);
extern int __fastcall fn_465760(Obj466250 *self);

int __fastcall t_466250(Obj466250 *self, void *arg)
{
    if (!fn_4651a0(self->field_0, self->field_5b0, self, arg)) {
        return 0;
    }
    return fn_465760(self) != 0;
}
