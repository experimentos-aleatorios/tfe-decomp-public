#include <ctype.h>
/*
PORT NOTES:
- Target: PC.EXE VA 0x0046ce00 (TU 28, GAME), 608 B span.
- __fastcall: ecx = char *str. Returns int key code.
*/
#include <stdlib.h>
#include <string.h>

#pragma intrinsic(strlen, strcmp)

typedef struct KeyName {
    int key;
    char *name;
} KeyName;

extern KeyName g_004b8468[72];
extern char *g_004b86a8[];
extern char g_004b88bc[];
extern char g_004b88c0[];
extern int __cdecl _strcmpi(const char *s1, const char *s2);

int __fastcall t_46ce00(char *str)
{
    char buf[80];
    char *s;
    int i;
    int result;

    i = 1;
    while (i < 72) {
        if (strcmp(str, g_004b8468[i].name) == 0) {
            return g_004b8468[i].key;
        }
        i++;
    }

    s = str;
    buf[16] = 0;
    if (*s != 0) {
        do {
            if (!isalpha(*s)) break;
            buf[16 + strlen(buf + 16) + 1] = 0;
            buf[16 + strlen(buf + 16)] = *s;
            s++;
        } while (*s != 0);
    }

    if (_strcmpi(buf + 16, g_004b88c0) != 0) {
        if (_strcmpi(buf + 16, g_004b88bc) != 0) {
            return 0;
        }
    }

    buf[0] = 0;
    if (*s != 0) {
        do {
            if (!isdigit(*s)) break;
            buf[strlen(buf) + 1] = 0;
            buf[strlen(buf)] = *s;
            s++;
        } while (*s != 0);
    }

    result = atol(buf) - 1;
    result = (result << 8) | 0xFF;
    if (_strcmpi(buf + 16, g_004b88c0) == 0) {
        result |= 0x8000;
    }

    if (*s == 'b') {
        s++;
        buf[0] = 0;
        if (*s != 0) {
            do {
                if (!isdigit(*s)) break;
                buf[strlen(buf) + 1] = 0;
                buf[strlen(buf)] = *s;
                s++;
            } while (*s != 0);
        }
        result |= atol(buf) << 24;
        return result;
    }

    for (i = 0; i < 5; i++) {
        if (_strcmpi(g_004b86a8[i], s) == 0) {
            i <<= 16;
            result |= i;
            break;
        }
    }
    return result;
}
