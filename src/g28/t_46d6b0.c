#include <stdio.h>
#include <string.h>
#pragma intrinsic(memcpy, strcpy)

int __fastcall t_46d6b0(FILE *f, char *dst)
{
    char buf[256];

    if (fread(buf, 1, 1, f) == 0) {
        return 0;
    }

    if (fread(buf + 1, 1, 1, f) != 0) {
        char nl = '\n';
        char *p = buf + 2;
        while (1) {
            if (p[-1] == nl) break;
            if (fread(p++, 1, 1, f) == 0) break;
        }
    }

    strcpy(dst, buf);
    return 1;
}
