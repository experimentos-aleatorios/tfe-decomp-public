/*
 * src/g00/t_4062b0.c -- Clean C reconstruction of 0x004062b0 (137 B + 7 B align = 144 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004062b0..0x00406340 (TU 0, GAME).
 * - Semantics: Strips directory prefix from a path string s in place. Copies s into a local
 *   128-byte buffer with a leading NUL, scans backward for the last separator ('/', '\\',
 *   ':' or NUL) and copies the remainder (filename) back into s.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 144/144 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <string.h>

void __fastcall t_4062b0(char *s)
{
    char buf[128];
    char *q;
    char c;

    buf[0] = '\0';
    strcpy(buf + 1, s);

    q = buf + strlen(s);
    c = *q;
    q--;
    while (c != '\0' && c != '/' && c != '\\' && c != ':') {
        c = *q;
        q--;
    }

    strcpy(s, q + 2);
}
