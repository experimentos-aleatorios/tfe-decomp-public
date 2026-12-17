/*
 * probes/r_475310/cand.c -- candidate
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00475310 (TU 31, GAME).
 * - __fastcall(obj in ecx, dest in edx).
 * - Block-scoped filtered buffer to control stack frame/layout.
 */
#include <stdio.h>
#include <string.h>

#pragma intrinsic(strlen)

extern char *__fastcall fn_474fa0(void *obj, int *disp);
extern int __fastcall fn_474fc0(void *obj);

extern char g_004bd940[];
extern char g_004bd94c[];
extern char g_004bd958[];
extern char g_004bd95c[];

int __fastcall t_475310(void *obj, char *dest)
{
    int disp;
    int line;
    char filtered[256];
    char *out;
    char *name;
    unsigned int i;

    out = filtered;
    name = fn_474fa0(obj, &disp);
    line = fn_474fc0(obj);
    i = 0;
    if (strlen(name) != 0) {
        do {
            char c = name[i];
            if (c > ' ')
                *out++ = c;
            i++;
        } while (i < (int)strlen(name));
    }
    *out = '\0';

    if (disp == -1) {
        sprintf(dest, g_004bd95c, (unsigned int)obj);
    } else {
        sprintf(dest, g_004bd958, filtered);
    }
    dest += strlen(dest);
    if (line != -1) {
        sprintf(dest, g_004bd94c, line);
    } else if (disp != -1) {
        sprintf(dest, g_004bd940, disp);
    }

    return 1;
}
