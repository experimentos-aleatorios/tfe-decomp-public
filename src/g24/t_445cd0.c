/*
 * probes/r_445cd0/READABLE.c -- Clean C reconstruction of 0x00445cd0 (81 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00445cd0..0x00445d20 (TU 24, GAME).
 * - Semantics: Checks a global flag word through pointer g_004b5c58; if bit 0x2000
 *   (byte bit 0x20 in high byte) is set, returns early. If word g_004c6558 == 5,
 *   calls fn_418d80() and, when (result & 0x7f) == 0 and g_00a5c7b4 bit 0x20 is
 *   clear, sets that bit and snapshots g_004c6538 into g_00a5c7b0. Finally, if
 *   g_004c6558 == 9, tail-jumps to fn_445b80().
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (96/96 B, 0 differing), verify --plant PLANT OK,
 *   lawcheck --strict-code CLEAN.
 */

typedef struct FlagObj {
    unsigned int flags;
} FlagObj;

extern FlagObj *g_004b5c58;
extern short g_004c6558;
extern int g_004c6538;
extern unsigned short g_00a5c7b4;
extern int g_00a5c7b0;

extern unsigned char __fastcall fn_418d80(void);
extern void __fastcall fn_445b80(void);

void __fastcall t_445cd0(void)
{
    if (g_004b5c58->flags & 0x2000)
        return;

    if (g_004c6558 == 5) {
        if ((fn_418d80() & 0x7f) == 0) {
            if ((g_00a5c7b4 & 0x20) == 0) {
                g_00a5c7b4 |= 0x20;
                g_00a5c7b0 = g_004c6538;
            }
        }
    }

    if (g_004c6558 == 9)
        fn_445b80();
}
