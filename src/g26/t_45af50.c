/*
 * probes/r_45af50/READABLE.c -- Clean C reconstruction of 0x0045af50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045af50 (GAME / TU 26), 245 B code / 256 B span.
 * - Inputs: __fastcall path (ECX) and open flags (EDX); returns the file handle
 *   or error code produced by fn_471230.
 * - Copies path into a 256-byte work buffer, normalises it with fn_471170,
 *   optionally probes an existing file via fn_45ae80/fn_470ef0, then opens it
 *   with fn_471230 and formats a diagnostic via fn_49c8f0/fn_45b2b0 on failure.
 * - g_00546af8 gates the fast path; g_004aa12c is the KERNEL32!GetLastError
 *   IAT slot. g_004b61b0/cc/e8 are the three error format literals.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS, 0 differing bytes; lawcheck --strict-code CLEAN;
 *   verify.py --plant PLANT OK.
 */

typedef unsigned int u32;

extern int g_00546af8;

extern const char g_004b61b0[];
extern const char g_004b61cc[];
extern const char g_004b61e8[];

extern char *__cdecl strcpy(char *dst, const char *src);
extern int __fastcall fn_45ae80(char *path);
extern void __cdecl fn_45b2b0(int code, const char *msg);
extern void __fastcall fn_45c040(char *path);
extern int __fastcall fn_470ef0(char *path);
extern void __fastcall fn_471170(char *path);
extern int __fastcall fn_471230(char *path, u32 flags);
extern int __cdecl fn_49c8f0(char *dst, const char *fmt, ...);
extern u32(__stdcall *g_004aa12c)(void);

int __fastcall t_45af50(char *path, u32 flags)
{
    char buf[256];
    char msg[256];
    int handle;

    strcpy(buf, path);
    fn_471170(buf);

    if (g_00546af8 != 0) {
        if (fn_45ae80(path) == 0 && (flags & 0x103u) == 0) {
            handle = fn_470ef0(buf);
            if (handle != 0) {
                return handle;
            }
        }
    }

    fn_45c040(buf);
    handle = fn_471230(buf, flags);
    if (handle < 0) {
        u32 err = g_004aa12c();
        if (err == 2) {
            fn_49c8f0(msg, g_004b61e8, buf);
        } else if ((flags & 0x100u) != 0) {
            fn_49c8f0(msg, g_004b61cc, buf);
        } else {
            fn_49c8f0(msg, g_004b61b0, buf);
        }
        fn_45b2b0(0x31, msg);
    }

    return handle;
}
