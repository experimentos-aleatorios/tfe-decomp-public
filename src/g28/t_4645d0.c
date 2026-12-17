/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x004645d0..0x004645da (10 B code / 16 B span, TU 28 GAME).
 * Semantics: Calls fn_4645e0() then tail-calls fn_4645f0().
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_4645e0(void);
extern void __fastcall fn_4645f0(void);

void __fastcall t_4645d0(void)
{
    fn_4645e0();
    fn_4645f0();
}
