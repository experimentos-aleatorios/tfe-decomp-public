/*
 * src/g14/t_42e350.c -- Clean C reconstruction of 0x0042e350 (90 B code + 6 B align = 96 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042e350..0x0042e3b0 (TU 14).
 * - Semantics: Extracts the field-th pipe-delimited ('|') component of the
 *   NUL-terminated string in ECX, writing the result back over the same buffer.
 *   A 64-byte local scratch buffer accumulates the selected component; when
 *   the requested field is exhausted (or an empty field is reached), a NUL is
 *   stored and the scratch result is copied back with strcpy.
 * - Inputs (fastcall): ECX = char *str, EDX = int field (zero-based index).
 * - No globals, no calls other than the compiler-generated strcpy inline code.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

#include <string.h>

void __fastcall t_42e350(char *str, int field)
{
    char *orig = str;
    char buf[64];
    char *out = buf;
    char c = *str++;

    while (c != '\0') {
        if (c == '|') {
            if (field == 0) {
                c = '\0';
                break;
            }
            --field;
            out = buf;
        } else {
            *out++ = c;
        }
        c = *str++;
    }
    *out = c;

    strcpy(orig, buf);
}
