/*
 * probes/r_453460/READABLE.c
 *
 * MATCHED: 0x00453460..0x004534d0 (100 B code / 112 B span, TU g26)
 * Verification: VERIFIED_MATCH_STOP (0 diff, 9/9 relocs, lawcheck CLEAN, PLANT OK)
 *
 * PORT NOTES:
 * - Compiler flags: default `/nologo /Gr /O2 /c` (MSVC 5.0 SP3).
 * - Sections: `.text` only (no `.rdata`/`.data`/`.bss`).
 * - Semantics: Checks flag bits in g_00a5c7b4 and accumulates results from
 *   fn_4534d0 into g_00a692d4 / g_00a692d8 depending on which flags are set.
 * - Breakthrough: Making the second `if (g_00a5c7b4 & 0x20u)` a sequential sibling
 *   statement (rather than nested inside the first `if (flags & 0x20u)`) makes MSVC 5.0
 *   emit 32-bit `mov eax, ds:0xa5c7b4` (`a1`) instead of 8-bit `mov al, ds:0xa5c7b4` (`a0`)
 *   while still jumping directly to `ret` on the false path (`d=1 -> 0`).
 */

extern unsigned int g_00a5c7b4;
extern int g_00a692d4;
extern int g_00a692d8;
extern int __fastcall fn_4534d0(void *this_, int param);

void __fastcall t_453460(void *this_)
{
    unsigned int flags = g_00a5c7b4;
    short masked = (short)(flags & 0x800u);
    int self = (int)this_;

    if (masked) {
        g_00a692d4 += fn_4534d0((void *)self, 8);
        return;
    }
    if (flags & 0x20u) {
        g_00a692d4 += fn_4534d0((void *)self, 0x28);
    }
    if (g_00a5c7b4 & 0x20u) {
        g_00a692d8 += fn_4534d0((void *)self, 0x12);
    }
}
