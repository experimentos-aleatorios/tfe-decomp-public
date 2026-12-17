/*
 * probes/r_478550/READABLE.c -- Clean C reconstruction of 0x00478550 (100 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00478550..0x004785c0 (TU 31); 100 B code, 12 B tail padding.
 * - Semantics: Searches the 14-entry 24-byte table at 0x004bddd8 for an entry
 *   whose first dword equals `id`. On a hit, copies entry dwords +4..+20 to
 *   the five caller-supplied output pointers and returns 1; otherwise 0.
 * - Inputs: `id` in ECX, `out4` in EDX; `out8`, `outC`, `out10`, `out14` on stack
 *   (__fastcall, callee pops 0x10 bytes of stack arguments).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Tx3dfInfo {
    int id;
    int field4;
    int field8;
    int fieldC;
    int field10;
    int field14;
} Tx3dfInfo; /* sizeof == 0x18 */

extern Tx3dfInfo g_004bddd8[14];

int __fastcall t_478550(int id, int *out4, int *out8, int *outC, int *out10, int *out14)
{
    int i;

    for (i = 0; i < 14; i++) {
        if (id == g_004bddd8[i].id) {
            *out4 = g_004bddd8[i].field4;
            *out8 = g_004bddd8[i].field8;
            *outC = g_004bddd8[i].fieldC;
            *out10 = g_004bddd8[i].field10;
            *out14 = g_004bddd8[i].field14;
            return 1;
        }
    }

    return 0;
}
