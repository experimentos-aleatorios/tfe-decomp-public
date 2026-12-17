/*
 * probes/r_43b0b0/READABLE.c -- Clean C reconstruction of 0x0043b0b0 (61 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0043b0b0..0x0043b0ed (TU 20, 61 B code / 64 B span).
 * - Semantics: Initializes two heap buffers on the object by calling
 *   fn_42dd70(size, 0). Stores results at +0x2184 and +0x2188.
 *   Returns 1 if the first allocation fails; otherwise returns 1 when the
 *   second allocation is NULL, 0 on success.
 * - Caller-visible behavior matches disasm: sete cl / mov eax,ecx for second.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (64/61 B span, 0 differing), lawcheck CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern void *__fastcall fn_42dd70(int size, int param);

typedef struct Obj43B0B0 {
    unsigned char pad0[0x2184];
    void *buf1; /* +0x2184 */
    void *buf2; /* +0x2188 */
} Obj43B0B0;

int __fastcall t_43b0b0(Obj43B0B0 *self)
{
    self->buf1 = fn_42dd70(0x7828, 0);
    if (self->buf1 == 0) {
        return 1;
    }
    self->buf2 = fn_42dd70(0xc334, 0);
    return self->buf2 == 0;
}
