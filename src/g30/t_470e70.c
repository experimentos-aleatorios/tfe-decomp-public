/*
 * probes/r_470e70/READABLE.c -- Reconstruction of 0x00470e70
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00470e70..0x00470ec0 (72 B code, 80 B span).
 * - Semantics: Linear probe over `count` entries (stride 0x80 bytes) starting
 *   at `cur`, calling fn_49e460(base, cur). Returns `cur` when the callee
 *   reports a match (== 0), NULL on error (< 0) or when no match is found.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int __cdecl fn_49e460(void *base, void *cur);

void *__fastcall t_470e70(void *base, void *cur, int count)
{
    int i;
    int r;

    for (i = 0; i < count; i++) {
        r = fn_49e460(base, cur);
        if (r == 0)
            return cur;
        if (r < 0)
            return 0;
        cur = (char *)cur + 0x80;
    }
    return 0;
}
