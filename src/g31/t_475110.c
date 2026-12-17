/*
 * probes/r_475110/READABLE.c -- Clean C reconstruction of 0x00475110 (82 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00475110..0x00475162 (TU 31, 82 B code + 14 B align nops).
 * - Semantics: __fastcall(ecx=self, edx=unused, stack arg=out).
 *   If self->field0 != 0: scans 8 bytes at self, copies printable ASCII
 *   (0x20..0x7E, i.e. c > 0x1f && c < 0x7f) to out, skipping others;
 *   null-terminates. If self->field0 == 0: copies NUL-terminated string at
 *   self->field4 + unused to out (including NUL) via strcpy.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

#include <string.h>

typedef struct T475110 {
    int field0;
    const char *field4;
} T475110;

void __fastcall t_475110(T475110 *self, int unused, char *out)
{
    int i;
    char *dst;

    if (self->field0 != 0) {
        dst = out;
        for (i = 0; i < 8; i++) {
            unsigned char c = ((unsigned char *)self)[i];
            if (c > 0x1f && c < 0x7f) {
                *dst = (char)c;
                dst++;
            }
        }
        *dst = 0;
    } else {
        strcpy(out, self->field4 + unused);
    }
}
