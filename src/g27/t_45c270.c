#include <stdio.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0045c270 (TU 27, 156 B code / 160 B span)
 * In-place string normalization: collapse runs of '>' into single '>'.
 * __fastcall: ecx = char *str
 */
#include <string.h>
#pragma intrinsic(memcpy, strcpy)

void __fastcall t_45c270(char *str)
{
    char buf[256];
    unsigned short i;
    unsigned short j;
    char c;

    i = 0;
    j = 0;
    c = *str;
    if (c != 0) {
        do {
            c = i[str];
            if (c == '>') {
                goto check_gt;
inner_gt:
                i++;
                c = i[str];
                if (c == 0)
                    goto done_gt;
check_gt:
                if (c == '>')
                    goto inner_gt;
done_gt:
                i--;
                buf[j] = '>';
            } else {
                buf[j] = c;
            }
            i++;
            j++;
        } while (str[i] != 0);
    }
    buf[j] = 0;
    strcpy(str, buf);
}
