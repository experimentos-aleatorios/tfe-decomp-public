/*
 * probes/r_45b300/READABLE.c -- Clean C reconstruction of 0x0045b300 (182 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045b300..0x0045b3c0 (TU 26, GAME).
 * - Semantics: Formats an asset/resource path into a 4096-byte stack buffer
 *   (looking up ctx in sentinel-terminated table g_4b6248 when nonzero, else
 *   formatting name with g_004ae96c), then checks g_a89304 callback or falls
 *   back to fn_471410.
 * - Calling convention: __fastcall (ecx=ctx, edx=name, 1 stack arg flag), ret 4.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 span (182 B code), 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant OK.
 */
extern const char g_004ae96c[];
extern const char g_4b6854[];
extern const char g_4b6840[];
extern int g_4b6248[];
extern int (__fastcall *g_a89304)(char *, int);
extern int __fastcall fn_471410(char *, int, int);

#include <stdio.h>

int __fastcall t_45b300(int ctx, char *name, int flag)
{
    char buf[4096];
    int i;
    const char *s;

    if (ctx != 0) {
        i = 0;
        while (g_4b6248[i * 2] != -1) {
            if (g_4b6248[i * 2] == ctx) {
                s = (const char *)g_4b6248[i * 2 + 1];
                if (s != 0) {
                    sprintf(buf, g_4b6854, ctx, s, name);
                } else {
                    sprintf(buf, g_4b6840, ctx, 0);
                }
                break;
            }
            i++;
        }
    } else {
        sprintf(buf, g_004ae96c, name);
    }

    i = 0;
    if (g_a89304 != 0) {
        if (g_a89304(buf, ctx) != 0) {
            /* i == 0 */
        } else {
            i = fn_471410(buf, 1, ctx);
        }
    } else {
        i = fn_471410(buf, 1, ctx);
    }
    return i;
}
