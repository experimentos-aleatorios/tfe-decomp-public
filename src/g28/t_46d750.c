#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_46d750/cand.c -- reconstruction of 0x0046d750
 */
#pragma intrinsic(memcpy, strcpy)

typedef struct TexInfo {
    int f0;
    int f4;
    int f8;
    int fc;
} TexInfo;

typedef struct TexEntry {
    int f0;
    int f4;
    int f8;
    char *f12;
} TexEntry;

extern TexInfo *g_00a83cfc;
extern int g_00a84240;
extern int g_00a84144;
extern int g_00a83d40[];
extern char g_004b89e0;
extern TexEntry g_00a82ce0[];

extern int __fastcall fn_45af10(char *p);
extern short __fastcall fn_45af50(char *p, int n);
extern void __fastcall fn_45c040(char *dst);
extern char *__fastcall fn_45ec00(int size);
extern void __fastcall fn_46d5f0(char *p);
extern int __fastcall fn_46d6b0(void *h, char *dst);
extern void __fastcall fn_46dc80(void);
extern int __cdecl fn_49d8f0(void *stream);
extern void *__cdecl fn_49da80(char *path, char *mode);
extern int __cdecl fn_49db40(const char *s);

int __fastcall t_46d750(char *name, char *a2)
{
    int total;
    char line[0x100];
    char path[0x100];
    char palname[0x100]; /* stack-audit marker */

    if (*name == 0)
        return 0;
    if (fn_45af10(name) == 0)
        return 0;
    if (fn_45af50(name, 0x8000) < 0)
        return 0;

    fn_46d5f0(a2);

    total = g_00a83cfc->f8 * g_00a83cfc->fc;

    strcpy(path, name);
    fn_45c040(path);

    {
        int i;
        for (i = 0; i < (int)strlen(path); i++) {
            if (path[i] == '\\')
                path[i] = '/';
        }
    }

    g_00a84240 = 0;
    {
        void *h;
        h = fn_49da80(path, &g_004b89e0);

        while (fn_46d6b0(h, line)) {
            char *s;
            char *p;
            char *q;
            char c;
            int n;
            char *dst;

            g_00a82ce0[g_00a84240].f0 =
                (fn_49db40(line + 3) + fn_49db40(line) * 60) * 15 +
                fn_49db40(line + 6) / 2;

            s = line + 8;
            while ((unsigned char)*s < '0' || (unsigned char)*s > '9')
                s++;

            g_00a82ce0[g_00a84240].f4 =
                (fn_49db40(s + 3) + fn_49db40(s) * 60) * 15 +
                fn_49db40(s + 6) / 2;

            {
                int j;

                n = 0;
                j = 0;
                while (line[j++] != '{')
                    ;
                c = line[j];
                while (c != '}') {
                    palname[n++] = c;
                    c = line[++j];
                }
                palname[n] = 0;
            }

            g_00a82ce0[g_00a84240].f8 = (int)strlen(palname);
            g_00a82ce0[g_00a84240].f12 = fn_45ec00((int)strlen(palname) + 1);
            strcpy(g_00a82ce0[g_00a84240].f12, palname);

            g_00a84240++;
        }

        fn_49d8f0(h);
    }
    g_00a84144 = 0;
    fn_46dc80();

    {
        int *ptr;
        int val;

        val = 0;
        ptr = g_00a83d40;
        while ((int)ptr < (int)&g_00a83d40[0x100]) {
            *ptr = val;
            ptr++;
            val += total;
        }
    }

    return 1;
}
