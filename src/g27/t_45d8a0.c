/*
 * probes/r_45d8a0/READABLE.c -- Clean C reconstruction of 0x0045d8a0 (22 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d8a0..0x0045d8b6 (TU 27, GAME).
 * - Semantics: __fastcall method on an object with int fields at +4 and +8.
 *   Reads field8 and field4, decrements each, then forwards to fn_45e470
 *   (__fastcall, ecx=self, edx=0) with stack args (0, field4-1, field8-1, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 22/22 B code, 32 B span, 0 differing bytes, lawcheck CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern void __fastcall fn_45e470(void *ecx, int edx, int a1, int a2, int a3, int a4);

typedef struct Obj45d8a0 {
    char pad0[4];
    int field4;
    int field8;
} Obj45d8a0;

void __fastcall t_45d8a0(Obj45d8a0 *self)
{
    int a;
    int b;

    a = self->field8 - 1;
    b = self->field4 - 1;
    fn_45e470(self, 0, 0, b, a, 0);
}
