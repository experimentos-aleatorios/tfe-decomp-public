/*
 * probes/r_42d0b0/READABLE.c -- Clean C reconstruction of 0x0042d0b0 (152 B + 8 B align = 160 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d0b0..0x0042d148 (GAME, TU 14). 13 relocations, 0 differing bytes.
 * - Semantics: whole-file loader.  Opens the named file through the package/IO layer
 *   (fn_459980(name, 0, 0)); on open failure it formats an error message into the shared
 *   message buffer g_004c6418 (sprintf with the "could not open" format string at
 *   0x004b3394) and returns NULL.  Otherwise it asks for the file length
 *   (fn_4599f0(handle, 0, 2)), stores it through *outSize, allocates the buffer with
 *   fn_42dd70(size, 0); on allocation failure it formats the second error message
 *   (0x004b3380), closes the handle (fn_459a90) and returns NULL.  It then rewinds the
 *   handle (fn_4599f0(handle, 0, 0)) and reads, retrying while a read returns fewer bytes
 *   than the full length (fn_459a60(handle, buf, size)), finally closes the handle and
 *   returns the filled buffer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py RESULT: PASS (differing=0, issues=[]), lawcheck --strict-code
 *   CLEAN, verify.py --plant PLANT OK.
 */

extern char g_004c6418;                 /* shared sprintf message buffer */
extern const char g_004b3394[];         /* "open failed" format string */
extern const char g_004b3380[];         /* "alloc failed" format string */

extern int __fastcall fn_459980(const char *name, int mode, int flags);
extern int __fastcall fn_4599f0(int handle, int arg, int mode);
extern int __fastcall fn_459a60(int handle, void *buf, int size);
extern void __fastcall fn_459a90(int handle);
extern void *__fastcall fn_42dd70(int size, int flags);
extern int sprintf(char *buf, const char *fmt, ...);

void * __fastcall t_42d0b0(const char *name, int *outSize)
{
    int handle;
    int size;
    void *buf;

    handle = fn_459980(name, 0, 0);
    if (handle == -1) {
        sprintf(&g_004c6418, g_004b3394, name);
        return 0;
    }

    size = fn_4599f0(handle, 0, 2);     /* 2 == SEEK_END: query file length */
    *outSize = size;

    buf = fn_42dd70(size, 0);
    if (buf == 0) {
        sprintf(&g_004c6418, g_004b3380, name);
        fn_459a90(handle);
        return 0;
    }

    do {
        fn_4599f0(handle, 0, 0);        /* 0 == SEEK_SET: rewind before reading */
    } while (fn_459a60(handle, buf, size) != size);

    fn_459a90(handle);
    return buf;
}
