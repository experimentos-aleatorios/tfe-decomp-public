/*
 * probes/r_4578c0/READABLE.c -- Clean C reconstruction of 0x004578c0 (29 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004578c0..0x004578e0 (TU 26, 29 B code + 3 B NOP pad).
 * - Semantics: __fastcall range check. ecx = base object pointer, stack arg =
 *   unsigned value. Returns 1 if value is within [obj, obj->end] inclusive,
 *   where end is the unsigned int at offset 0x927c0 in the object, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 32/32 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct R4578C0Obj {
    unsigned char pad0[0x927c0];
    unsigned int end; /* +0x927c0 */
} R4578C0Obj;

int __fastcall t_4578c0(R4578C0Obj *obj, void *unused, unsigned int value)
{
    if (value >= (unsigned int)obj) {
        if (value <= obj->end)
            return 1;
    }
    return 0;
}
