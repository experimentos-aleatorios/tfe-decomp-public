/*
 * probes/r_42df10/READABLE.c -- Clean C reconstruction of 0x0042df10
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042df10..0x0042e200 (TU 14, GAME, 741 B code / 752 B span).
 * - __fastcall(char *src, char *dst, int flags), ret 0x4 (1 stack arg).
 * - Normalizes special accented bytes in src via strncpy, then scans the 23-entry
 *   table g_004b33d8 via strncmp; on match copies repl2 (if flags&1 && repl2)
 *   via intrinsic strcpy or copies *repl1, advancing src by src_adv and dst
 *   accordingly; otherwise copies *src++. Null-terminates dst.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>

#pragma intrinsic(memcpy, strcpy)

typedef struct Entry4b33d8 {
    char *match;
    char *repl1;
    char *repl2;
    unsigned char src_adv;
    unsigned char dst_adv;
    unsigned char pad[2];
} Entry4b33d8;

extern char * __cdecl fn_49cb80(char *dst, const char *src, size_t n);
extern int __cdecl fn_49cb40(const char *a, const char *b, size_t n);

extern const char g_004b358c[];
extern const char g_004b357c[];
extern const char g_004b36e0[];
extern const char g_004b36dc[];
extern const char g_004b35ac[];
extern const char g_004b359c[];
extern const char g_004b36d8[];
extern const char g_004b36d4[];
extern const char g_004b35dc[];
extern const char g_004b36d0[];
extern const char g_004b36cc[];
extern const char g_004b36c8[];
extern const char g_004b356c[];
extern const char g_004b355c[];
extern const char g_004b36c4[];
extern const char g_004b36c0[];
extern const char g_004b36bc[];
extern const char g_004b36b8[];
extern const char g_004b36b4[];
extern const char g_004b36b0[];
extern const char g_004b36ac[];
extern const char g_004b35bc[];
extern const char g_004b35cc[];
extern const char g_004b3548[];

extern Entry4b33d8 g_004b33d8[];

void __fastcall t_42df10(char *src, char *dst, int flags)
{
    char *p;
    unsigned char b;
    int ebx;
    int found;
    char ch;

    p = src;

    while ((b = (unsigned char)*p) != 0) {

        if (b == 0xf3) fn_49cb80(p, g_004b358c, 1);
        if (b == 0xf2) fn_49cb80(p, g_004b357c, 1);
        if (b == 0xf6) fn_49cb80(p, g_004b36e0, 1);
        if (b == 0xf4) fn_49cb80(p, g_004b36dc, 1);
        if (b == 0xed) fn_49cb80(p, g_004b35ac, 1);
        if (b == 0xec) fn_49cb80(p, g_004b359c, 1);
        if (b == 0xef) fn_49cb80(p, g_004b36d8, 1);
        if (b == 0xee) fn_49cb80(p, g_004b36d4, 1);
        if (b == 0xe1) fn_49cb80(p, g_004b35dc, 1);
        if (b == 0xe0) fn_49cb80(p, g_004b36d0, 1);
        if (b == 0xe4) fn_49cb80(p, g_004b36cc, 1);
        if (b == 0xe2) fn_49cb80(p, g_004b36c8, 1);
        if (b == 0xfa) fn_49cb80(p, g_004b356c, 1);
        if (b == 0xf9) fn_49cb80(p, g_004b355c, 1);
        if (b == 0xfc) fn_49cb80(p, g_004b36c4, 1);
        if (b == 0xfb) fn_49cb80(p, g_004b36c0, 1);
        if (b == 0xe9) fn_49cb80(p, g_004b36bc, 1);
        if (b == 0xe8) fn_49cb80(p, g_004b36b8, 1);
        if (b == 0xeb) fn_49cb80(p, g_004b36b4, 1);
        if (b == 0xea) fn_49cb80(p, g_004b36b0, 1);
        if (b == 0xe7) fn_49cb80(p, g_004b36ac, 1);
        if (b == 0xdf) fn_49cb80(p, g_004b35bc, 1);
        if (b == 0xf1) fn_49cb80(p, g_004b35cc, 1);
        if (b == 0xbf) fn_49cb80(p, g_004b3548, 1);

        for (ebx = 0, found = 0; ebx < 23; ebx++) {
            if (fn_49cb40(p, g_004b33d8[ebx].match, g_004b33d8[ebx].src_adv) == 0) {
                found = ebx + 1;
                break;
            }
        }
        if (found-- != 0) {
            if ((flags & 1) && g_004b33d8[found].repl2 != 0) {
                strcpy(dst, g_004b33d8[found].repl2);
                dst += g_004b33d8[found].dst_adv;
            } else {
                *dst = *g_004b33d8[found].repl1;
                dst++;
            }
            p += g_004b33d8[found].src_adv;
        } else {
            *dst = *p;
            dst++;
            p++;
        }
    }

    *dst = '\0';
}
