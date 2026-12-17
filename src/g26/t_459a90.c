/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459a90..0x00459aa0 (TU 26, 13 B code / 16 B span)
 * - Semantics: returns -1 when the argument is -1, otherwise tail-calls fn_45b0e0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int __fastcall fn_45b0e0(int arg);

int __fastcall t_459a90(int arg)
{
    if (arg == -1) {
        return -1;
    }
    return fn_45b0e0(arg);
}
