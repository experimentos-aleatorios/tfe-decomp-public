/*
 * probes/r_405e20/READABLE.c -- Clean C reconstruction of 0x00405e20 (207 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405e20..0x00405ef0 (TU 0, GAME). 1 direct caller.
 * - Semantics: Builds an ISO-9660 path "\\<name>;1" in a 40-byte stack buffer, zeroes a
 *   6-int (24-byte) file-info record, polls fn_458320(info, path) until found, allocates
 *   a 2048-byte-sector-aligned buffer via fn_408ed0(((info[1] + 2047) / 2048) * 2048),
 *   reads the file into it via fn_405d90(path, buf, info), and returns the buffer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 207/207 code B (208 B span), 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <string.h>

extern const char g_004ae600[2]; /* "\\" */
extern const char g_004ae5fc[];  /* ";1" */

extern int __fastcall fn_458320(int *info, char *path);
extern void *__fastcall fn_408ed0(int size);
extern int __fastcall fn_405d90(char *path, void *dst, int *info);

void *__fastcall t_405e20(const char *name)
{
    char path[40];
    int info[6];
    void *buf;

    memcpy(path, g_004ae600, 2);
    strcat(path, name);
    strcat(path, g_004ae5fc);
    memset(info, 0, sizeof(info));

    while (!fn_458320(info, path)) {
    }

    buf = fn_408ed0(((info[1] + 2047) / 2048) * 2048);
    fn_405d90(path, buf, info);
    return buf;
}
