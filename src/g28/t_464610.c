/*
 * probes/r_464610/READABLE.c -- Clean C reconstruction of 0x00464610 (100 B + 12 B align = 112 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00464610..0x00464680 (TU 28, 100 B code / 112 B span).
 * - Semantics: Searches a 16-entry table (stride 0x28) at 0x004b7590 for a
 *   matching key (field +0). On match, copies 5 ints from fields +4..+0x14
 *   to the output pointers and returns 1. Returns 0 if not found.
 * - Calling convention: __fastcall (ecx=key, edx=out0, 4 stack args out1..out4).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Entry464610 {
    int key;
    int val0;
    int val1;
    int val2;
    int val3;
    int val4;
    char pad[16]; /* 0x28 total */
} Entry464610;

extern Entry464610 g_004b7590[16];

int __fastcall t_464610(int key, int *out0, int *out1, int *out2, int *out3, int *out4)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (key == g_004b7590[i].key) {
            *out0 = g_004b7590[i].val0;
            *out1 = g_004b7590[i].val1;
            *out2 = g_004b7590[i].val2;
            *out3 = g_004b7590[i].val3;
            *out4 = g_004b7590[i].val4;
            return 1;
        }
    }
    return 0;
}
