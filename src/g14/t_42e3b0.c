/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e3b0 (108B code / 112B span), TU 14 / GAME
 * - Function: __fastcall, 1 stack arg (ret 0x4)
 *   Signature: void __fastcall t_42e3b0(const char *key, const char *text, char *out)
 * - Semantics: Scans text for key prefix via strncmp. On match, skips
 *   separator chars (space, ':', tab) after key, copies value to out until
 *   '\n' or '\r', NUL-terminates, returns. On NUL/no-value/mismatch,
 *   advances by 1 byte and retries.
 * - Callee: strncmp (CRT cdecl)
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>

void __fastcall t_42e3b0(const char *key, const char *text, char *out)
{
    int len;
    char *d;
    const char *p;
    const char *k;

    k = key;
    len = (int)strlen(k);
    d = out;
    p = text;

    for (;;) {
        if (strncmp(p, k, len) == 0) {
            char c;

            c = p[len];
            p = p + len;
            if (c != 0) {
                while (c == ' ' || c == ':' || c == '\t') {
                    c = p[1];
                    p++;
                    if (c == 0) {
                        goto next;
                    }
                }
            }

next:
            c = *p;
            p++;
            if (c != 0) {
                for (;;) {
                    if (c == '\n') {
                        goto done;
                    }
                    if (c == '\r') {
                        goto done;
                    }
                    *d = c;
                    d++;
                    c = *p;
                    p++;
                    if (c == 0) {
                        break;
                    }
                }
            }
        }
        p++;
    }

done:
    *d = 0;
}
