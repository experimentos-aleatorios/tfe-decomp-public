/*
 * probes/r_45ba80/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045ba80..0x0045badf (TU 27, GAME).
 * - Semantics: Searches PathEntry table g_00a86858[40] for an entry with used==1,
 *   id1==a (ecx), id2==b (edx); on match copies that entry to g_00a865b0
 *   and clears g_00a864b0[0].
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo.
 */

#include <string.h>
#pragma intrinsic(memcpy)

typedef struct PathEntry {
    char name[256];
    int   id1;
    int   id2;
    int   used;
    int   reserved;
} PathEntry;

extern char g_00a864b0[];
extern char g_00a865b0[];
extern PathEntry g_00a86858[40];

void __fastcall t_45ba80(int a, int b)
{
    int i;
    int *p;
    int *end;

    i = 0;
    p = &g_00a86858[0].id1;
    end = &g_00a86858[40].id1;
    while (p < end) {
        if (p[2] == 1 && p[0] == a && p[1] == b) {
            memcpy(g_00a864b0 + 256, &g_00a86858[i], sizeof(PathEntry));
            g_00a864b0[0] = 0;
            return;
        }
        p += 68;
        i++;
    }
}
