/*
 * src/g27/t_45d020.c -- Clean C reconstruction of 0x0045d020 (192 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045d020..0x0045d0e0 (TU 27, GAME).
 * - Semantics: Split a space-delimited string into tokens. For each token,
 *   copy chars into a 512-byte stack buffer until space/NUL, NUL-terminate,
 *   allocate strlen(buf)+2 bytes via fn_49d140 (malloc), store pointer in
 *   outPtrs[*count], inline-strcpy buffer into it, increment *count.
 * - Signature: __fastcall(ecx=p, edx=count), stack arg outPtrs, ret 4.
 * - Compiler: MSVC 5.0 SP3 /O2 /Gr under wibo 1.2.0.
 */

#include <stdlib.h>
#include <string.h>

#pragma intrinsic(memcpy, strcpy)

extern void *__cdecl fn_49d140(unsigned int size);

void __fastcall t_45d020(char *p, unsigned short *count, char **outPtrs)
{
    char buf[512];
    char ch;
    unsigned int len;

    *count = 0;
    ch = *p;
    if (ch == 0) {
        return;
    }

    for (;;) {
        ch = *p;
        len = 0;
        while (ch != ' ' && ch != 0) {
            buf[len & 0xFFFFu] = ch;
            len++;
            p++;
            ch = *p;
        }
        buf[len & 0xFFFFu] = 0;
        {
            char *dst;
            unsigned short idx;
            dst = (char *)fn_49d140(strlen(buf) + 2);
            idx = *count;
            outPtrs[idx] = dst;
            strcpy(outPtrs[*count], buf);
        }
        (*count)++;
        if (*p == 0) {
            return;
        }
        p++;
    }
}
