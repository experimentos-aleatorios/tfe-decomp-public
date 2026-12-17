/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042ee50..0x0042ee65 (21 B, TU 14 / GAME).
 * - Semantics: sign-extends 16-bit index, looks up a word in a stride-20
 *   table at 0x00a37268, passes it to fn_42e8f0 (__stdcall).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int __fastcall fn_42e8f0(int a, short b, short c);

extern short g_00a37268[];

int __fastcall t_42ee50(short idx)
{
    short w = g_00a37268[(int)idx * 10];
    return fn_42e8f0(idx, w, w);
}
