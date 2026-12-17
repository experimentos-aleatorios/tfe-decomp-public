/*
 * probes/r_45b280/READABLE.c -- Clean C reconstruction of 0x0045b280
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b280..0x0045b2b0 (48 B code/span, TU 26, GAME).
 * - Semantics: Opens a resource via fn_45af50(a, 0x8000). On failure (-1)
 *   returns 0. Otherwise seeks to end via fn_45b1c0(handle, 0, 2), saves the
 *   resulting position, calls fn_45b0e0(handle), and returns the position.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

extern int __fastcall fn_45af50(int a, int flags);
extern int __fastcall fn_45b1c0(int handle, int offset, int whence);
extern void __fastcall fn_45b0e0(int handle);

int __fastcall t_45b280(int a)
{
    int handle;
    int pos;

    handle = fn_45af50(a, 0x8000);
    if (handle == -1) {
        return 0;
    }

    pos = fn_45b1c0(handle, 0, 2);
    fn_45b0e0(handle);
    return pos;
}
