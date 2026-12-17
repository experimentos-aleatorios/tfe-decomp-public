/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477f50 (TU 31, GAME), 33 B code / 48 B span.
 * - Semantics: Copies a projection/camera-like 5-field snapshot from source
 *   object to destination struct: 4 consecutive dwords from src+0x08..+0x14
 *   to dst+0x00..+0x0C, and one dword from src+0x418 to dst+0x10.
 * - ABI: __fastcall; src in ECX, dst in EDX.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen RESULT: PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */

typedef struct Dst477f50 {
    int field0;
    int field4;
    int field8;
    int fieldC;
    int field10;
} Dst477f50;

typedef struct Src477f50 {
    char pad0[0x08];
    int field8;
    int fieldC;
    int field10;
    int field14;
    char pad18[0x418 - 0x18];
    int field418;
} Src477f50;

void __fastcall t_477f50(Src477f50 *src, Dst477f50 *dst)
{
    dst->field0 = src->field8;
    dst->field4 = src->fieldC;
    dst->field8 = src->field10;
    dst->fieldC = src->field14;
    dst->field10 = src->field418;
}
