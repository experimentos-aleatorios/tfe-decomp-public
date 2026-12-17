#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma intrinsic(memcpy, strcpy, strcat)

/*
 * PORT NOTES:
 * t_457ae0 @ 00457ae0 (498 B code / 512 B span, TU 26 GAME)
 */

typedef struct Entry {
    int a;
    int b;
    unsigned char pad[0x48];
    int buf0;
    int buf1;
    short s58;
    short s5a;
    short s5c;
    short s5e;
    short s60;
    short s62;
    char tail[0xb0];
} Entry;

typedef struct Entry114 {
    void *handle;
    int pad4;
    int field8;
    int fieldC;
    int field10;
    char pad[0x100];
} Entry114;

extern Entry g_005105b0[];
extern Entry114 g_005106b0[];
extern int g_005349e8;
extern int g_005349ec;
extern int g_005349f4;

extern int __fastcall fn_45af10(void *arg);
extern void *__fastcall fn_46b290(char *name, int param);
extern int sprintf(char *buf, const char *fmt, ...);

extern const char g_004b5db8[]; /* "./WAV/%s" */
extern const char g_004b5dc4[]; /* ".WAV" */

Entry *__fastcall t_457ae0(char *name)
{
    char stack[0x114];
    char *p;
    char *dst;
    int len;
    int n;
    char bl;
    int idx;
    char dot;

    len = strlen(name);
    bl = 0;
    dst = stack + 0x80;
    strcpy(dst, name);

    dot = dst[len - 4];
    g_005349e8 = 1;
    if (dot != '.') {
        strcat(stack + 0x80, (char *)g_004b5dc4);
    }

    n = strlen(stack + 0x80);
    p = stack + 0x80 + n;
    while (*p != '\\') {
        if (*p == '/') break;
        --p;
        ++bl;
        if ((signed char)bl == n) break;
    }
    if ((signed char)bl != n) ++p;

    sprintf(stack, g_004b5db8, p);

    memcpy(&g_005105b0[g_005349ec], stack, sizeof(Entry));
    g_005106b0[g_005349ec].handle = 0;
    if (*p == '_') {
        g_005106b0[g_005349ec].field8 = 1;
    } else {
        g_005106b0[g_005349ec].field8 = 0;
    }
    g_005106b0[g_005349ec].fieldC = 0;
    g_005106b0[g_005349ec].field10 = 0;

    if (fn_45af10(&g_005105b0[g_005349ec])) {
        g_005106b0[g_005349ec].handle =
            fn_46b290((char *)&g_005105b0[g_005349ec], 4);
        g_005349f4++;
    } else if (fn_45af10((char *)&g_005105b0[g_005349ec] + 0x80)) {
        g_005106b0[g_005349ec].handle =
            fn_46b290((char *)&g_005105b0[g_005349ec] + 0x80, 4);
        g_005349f4++;
    }

    return &g_005105b0[g_005349ec++];
}
