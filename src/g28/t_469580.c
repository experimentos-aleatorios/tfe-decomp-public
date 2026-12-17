/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00469580..0x00469590 (8 B code, 16 B span)
 * - Semantics: Sign-extends a 16-bit argument to 32-bit and tail-calls fn_4582e0.
 *   Likely a mid-function tail split / thunk (0 direct callers, backward branch outside span).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_4582e0(int arg);

void __fastcall t_469580(short arg)
{
    fn_4582e0((int)arg);
}