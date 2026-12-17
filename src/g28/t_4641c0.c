/*
 * probes/r_4641c0/READABLE.c -- Clean C reconstruction of 0x004641c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004641c0 (55 B code / 64 B span, TU 28, GAME)
 * - Semantics: __fastcall initializer for a display/video config object.
 *   Stores 0 to +0x3c8, -1 to +0x04 and +0x3b8, 640 (0x280) to +0x3bc,
 *   480 (0x1e0) to +0x3c0, and 16 (0x10) to +0x3c4, then returns `this`.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (built=64, target_code=55, target_span=64,
 *   differing=0, relocs=0), lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct R4641C0 {
    char pad0[0x04];
    int field_04;
    char pad08[0x3b8 - 0x08];
    int field_3b8;
    int field_3bc;
    int field_3c0;
    int field_3c4;
    int field_3c8;
} R4641C0;

R4641C0 *__fastcall t_4641c0(R4641C0 *this)
{
    this->field_3c8 = 0;
    this->field_04 = -1;
    this->field_3b8 = -1;
    this->field_3bc = 0x280;
    this->field_3c0 = 0x1e0;
    this->field_3c4 = 0x10;
    return this;
}
