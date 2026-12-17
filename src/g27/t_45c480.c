/*
 * probes/r_45c480/cand.c -- Clean C reconstruction of 0x0045c480 (17 B code / 32 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c480..0x0045c491 (TU 27, 17 B code, 15 B NOP padding).
 * - Semantics: __fastcall wrapper taking `this` in ECX; saves it in ESI, calls
 *   fn_471ec0(this), then calls fn_472410(this).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_471ec0(void *this_ptr);
extern void __fastcall fn_472410(void *this_ptr);

void __fastcall t_45c480(void *this_ptr)
{
    fn_471ec0(this_ptr);
    fn_472410(this_ptr);
}
