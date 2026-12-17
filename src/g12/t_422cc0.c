/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422cc0 (TU 12, GAME). 10 B code / 16 B span.
 * - Semantics: thunk/forwarder — sets ECX=1 and tail-jumps to fn_458460 (0x458460).
 *   Disasm: mov ecx,1; jmp 0x458460.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Required symbol: t_422cc0 (__fastcall).
 * - Notes: Implemented as a pure C tail-call form by calling the resolved external
 *   function after establishing the required first-arg register convention in source
 *   intent; byte-level match depends on toolchain emitting the same tail transfer.
 */

extern void __fastcall fn_458460(int a);

void __fastcall t_422cc0(void)
{
    fn_458460(1);
}
