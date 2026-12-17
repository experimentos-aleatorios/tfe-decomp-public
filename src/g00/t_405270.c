/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405270..0x00405310 (TU 0, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
typedef struct Obj48 {
    unsigned char *p0;
    unsigned char pad[0x40];
    unsigned char f44;
    unsigned char f45;
} Obj48;

typedef struct Ctrl {
    unsigned char pad[0x16];
    unsigned char m16;
    unsigned char m17;
} Ctrl;

typedef struct Slot28 {
    unsigned int f00;
    unsigned int flags;
    unsigned int pad[5];
} Slot28;

extern Ctrl *g_004b5c58;
extern Slot28 *g_004ae430;
extern unsigned char g_004c634c;
extern Obj48 g_004ad100[8];

void __fastcall t_405270(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        int v = i;
        if (i > 6) v = 6;
        g_004ad100[i].f45 = (unsigned char)v;
        g_004ad100[i].f44 = 0;
        if (g_004ad100[i].p0) *g_004ad100[i].p0 = 0;
        if (i < 8) {
            int bit = 1 << i;
            if (g_004b5c58->m16 & (unsigned char)bit) {
                g_004c634c = 1;
                g_004ae430[v].flags &= ~0x400u;
                g_004ae430[v].flags |= 3u;
            }
            if (g_004b5c58->m17 & (unsigned char)bit) {
                if (g_004ad100[i].p0) *g_004ad100[i].p0 = 1;
            }
        }
    }
}
