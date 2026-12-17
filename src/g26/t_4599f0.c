/*
 * src/g26/t_4599f0.c -- Clean C reconstruction of 0x004599f0 (109 B / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004599f0..0x00459a60 (TU 26, GAME).
 * - Semantics: Validated seek wrapper (pclseek). Maps whence 0/1/2 into origin
 *   and calls fn_45b1c0(ctx, offset, origin). For any other whence value, logs
 *   "Bad flag in pclseek" via fn_45b2b0(0, g_004b5e04) without initializing
 *   origin, matching PC.EXE's exact codegen with zero hacks (cleanly redeeming
 *   the former HELD_BACK.md entry).
 * - Calling convention: __fastcall (ctx in ECX, offset in EDX, whence on
 *   stack); callee-cleanup ret 4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int __fastcall fn_45b1c0(int ctx, int offset, int whence);
extern int __cdecl fn_45b2b0(int a1, const char *fmt, ...);
extern const char g_004b5e04[];

int __fastcall t_4599f0(int ctx, int offset, int whence)
{
    int origin;

    switch (whence) {
    case 0:
        origin = 0;
        break;
    case 1:
        origin = 1;
        break;
    case 2:
        origin = 2;
        break;
    default:
        fn_45b2b0(0, g_004b5e04);
        break;
    }
    return fn_45b1c0(ctx, offset, origin);
}
