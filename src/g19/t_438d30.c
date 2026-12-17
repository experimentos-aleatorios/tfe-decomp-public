/*
 * probes/r_438d30/READABLE.c -- Clean C reconstruction of 0x00438d30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00438d30..0x00438d54 (36 B code, 48 B span in TU 19).
 * - Semantics: Initializes 128-byte table at 0x00a2f980. For each index i in
 *   [0, 128), stores (i / 3) * 3, the largest multiple of 3 not exceeding i.
 * - Globals: g_00a2f980[128] (unsigned char table at VA 0x00a2f980).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, PLANT OK.
 */

extern unsigned char g_00a2f980[128];

void __fastcall t_438d30(void)
{
    int i;
    for (i = 0; i < 128; i++) {
        g_00a2f980[i] = (unsigned char)((i / 3) * 3);
    }
}
