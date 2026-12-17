/*
 * probes/r_408c70/cand.c
 */
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

typedef struct State {
    int queue2Count;
    int queue1Count;
} State;

typedef struct Rect {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern AnimInfo *g_00a2fa00;
extern State g_00a69368;
extern int g_00a6a310;
extern unsigned short *g_00a35f98;

extern void __fastcall fn_408200(Rect *rect, int x, unsigned int id, int a, int b);

short __fastcall t_408c70(Rect *rect, int x, int arg1, int unused, int arg3)
{
    unsigned short *grid;
    int col0;
    int col1;
    int row0;
    int row1;
    int rc;

    g_00a69368.queue2Count = 0;
    g_00a69368.queue1Count = 0;

    grid = g_00a35f98 + 2;

    {
        int v;
        v = x + rect->left + 1;
        col0 = -(v / 512);
    }
    {
        int v;
        v = rect->left - x - 1;
        col1 = -(v / 512);
    }
    row0 = (rect->right - x - 1) / 512;
    row1 = (x + rect->right + 1) / 512;

    {
        int col = col0;
        if (col0 <= col1) {
            do {
                if (row0 <= row1) {
                    int rowByte = row0 * 512;
                    int rowCount = row1 - row0 + 1;
                    do {
                        unsigned int off;
                        unsigned int id;
                        unsigned short *node;

                        off = grid[(rowByte / 8) + col];
                        node = (unsigned short *)((char *)grid + off);
                        id = *node++;
                        while (id != 0xFFFFu) {
                            fn_408200(rect, x, id, arg1, arg3);
                            id = *node++;
                        }
                        rowByte += 512;
                    } while (--rowCount != 0);
                }
                col++;
            } while (col <= col1);
        }
    }

    g_00a6a310 = g_00a69368.queue1Count;

    {
        int col = col0;
        if (col0 <= col1) {
            do {
                if (row0 <= row1) {
                    int rowByte = row0 * 512;
                    rc = row1 - row0 + 1;
                    do {
                        unsigned int off;
                        unsigned int id;
                        unsigned short *node;

                        off = grid[(rowByte / 8) + col];
                        node = (unsigned short *)((char *)grid + off);
                        id = *node++;
                        while (id != 0xFFFFu) {
                            g_00a2fa00[id].field0 &= ~0x20u;
                            id = *node++;
                        }
                        rowByte += 512;
                    } while (--rc != 0);
                }
                col++;
            } while (col <= col1);
        }
    }

    return (short)rc;
}