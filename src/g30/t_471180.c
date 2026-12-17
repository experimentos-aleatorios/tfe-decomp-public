/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00471180..0x00471210 (130 B code / 144 B span, TU 30, GAME).
 * Semantics: If `name` contains no '.' character, appends extension `ext`
 * (skipping a leading '.' in `ext` if present) using intrinsic strcat.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>

#pragma intrinsic(strlen, strcat)

void __fastcall t_471180(char *name, const char *ext)
{
    short len;
    short i;

    len = (short)strlen(name);
    if (len != 0) {
        for (i = 0; i < len; i++) {
            if (name[i] == '.')
                break;
            if (i == len - 1) {
                if (*ext == '.')
                    strcat(name, ext + 1);
                else
                    strcat(name, ext);
            }
        }
    }
}
