/*
 * READABLE.c -- Clean C reconstruction of 0x0045b1c0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b1c0..0x0045b215 (TU 26, 85 B code / 96 B span).
 * - Semantics: Seek helper. If fastfile/stream mode flag g_00546af8 is set and
 *   fn_470ec0(ctx) reports seeking supported, delegates to fn_4710e0(ctx, offset,
 *   whence); on negative result reports "Cannot seek in fastfile" (g_004b6230)
 *   via fn_45b2b0(0, ...). Otherwise falls back to fn_4713c0(ctx, offset, whence).
 * - Calling convention: __fastcall (ecx=ctx, edx=offset, stack whence).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (built=96 target=85 span=96 differing=0), lawcheck CLEAN, PLANT OK.
 */

extern int g_00546af8;
extern const char g_004b6230[];

extern int __fastcall fn_470ec0(int ctx);
extern int __fastcall fn_4710e0(int ctx, int offset, int whence);
extern int __fastcall fn_4713c0(int ctx, int offset, int whence);
extern void __cdecl fn_45b2b0(int code, const char *msg);

int __fastcall t_45b1c0(int ctx, int offset, int whence)
{
    int result;

    if (g_00546af8 != 0 && fn_470ec0(ctx) != 0) {
        result = fn_4710e0(ctx, offset, whence);
        if (result < 0) {
            fn_45b2b0(0, g_004b6230);
        }
        return result;
    }

    return fn_4713c0(ctx, offset, whence);
}
