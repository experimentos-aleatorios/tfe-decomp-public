/*
 * probes/r_47dc50/READABLE.c -- Clean C reconstruction of 0x0047dc50 (25 B + 7 B nop = 32 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0047dc50..0x0047dc70 (TU 48, GAME).
 * - Semantics: Reads global object pointer g_00a7b3c8, loads its field at +0x3c,
 *   and invokes vtable slot +0x48 on that object with the object itself as the
 *   stdcall argument (target uses push+ecx=this call shape). Then stores 2 to
 *   global g_004c02d4.
 * - The slot is typed through a raw vtable function-pointer array and cast at
 *   the call site to preserve the exact call shape without inline asm.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (32/32 B span, 0 differing), verify --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

typedef struct Unknown3C {
    void (**vtbl)(void);
} Unknown3C;

typedef struct GlobalA7B3C8 {
    unsigned char pad0[0x3c];
    Unknown3C *field3c;
} GlobalA7B3C8;

extern GlobalA7B3C8 *g_00a7b3c8;
extern int g_004c02d4;

void __fastcall t_47dc50(void)
{
    Unknown3C *obj;

    obj = g_00a7b3c8->field3c;
    ((void (__stdcall *)(Unknown3C *self))obj->vtbl[18])(obj);
    g_004c02d4 = 2;
}
