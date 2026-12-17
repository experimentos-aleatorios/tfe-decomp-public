/*
 * probes/r_4012f0/READABLE.c -- Clean C reconstruction of 0x004012f0
 * (57 B code / 64 B span, GAME TU 0).
 *
 * PORT NOTES:
 * - Semantics: stops any active CD-DA playback (fn_401330), stores the 16-bit
 *   track/sector parameter into g_00a70af0, and invokes fn_458280 (PS1 CdControl
 *   wrapper) with (mode, &g_00a70af0, 0).
 * - Inputs/outputs: __fastcall (unsigned short track, unsigned char mode), void.
 * - Globals: g_00a70af0 (int, CD-DA parameter word).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00a70af0;
extern void __fastcall fn_401330(void);
extern void __fastcall fn_458280(int mode, int *param, int result);

void __fastcall t_4012f0(unsigned short track, unsigned char mode)
{
    fn_401330();
    g_00a70af0 = track;
    fn_458280(mode, &g_00a70af0, 0);
}
