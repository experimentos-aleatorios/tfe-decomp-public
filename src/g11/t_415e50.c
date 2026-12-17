#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_415e50/cand.c -- reconstruction of 0x00415e50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00415e50 (TU 11, GAME), __fastcall (self in ecx).
 * - Reads mode byte at +0x30; when 0x80, collects animation indices via
 *   fn_4412f0/fn_445a10 then sets/clears bit 0x20 on g_00a2fa00 entries.
 */
typedef struct AnimInfo AnimInfo;
struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[6];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
};

typedef struct Node Node;
struct Node {
    unsigned char pad0[0x0c];
    short fieldC;
    unsigned char padE[2];
    short field10;
    unsigned char pad12[0x1e];
    unsigned char field30;
};

extern AnimInfo *g_00a2fa00;

extern void __fastcall fn_448590(Node *self);
extern void __fastcall fn_4412f0(int a, int b, int c, void *d);
extern void __fastcall fn_445a10(int a, int *b, void *c, int d);

void __fastcall t_415e50(Node *self)
{
    int count;
    unsigned char field30;
    int fieldC;
    int field10;
    short arr[8];
    char buf[256];
    int i;
    unsigned int val;

    field30 = self->field30;
    fieldC = self->fieldC;
    field10 = self->field10;
    count = 0;
    if (field30 == 0x80) {
        fn_448590(self);
        fn_4412f0(0, fieldC, field10, arr);
        count = 0;
        fn_445a10(arr[2], &count, buf, 250);
        for (i = 0; i < count; i++) {
            int idx = ((short *)buf)[i];
            val = g_00a2fa00[idx].field0;
            if (!(val & 0x20)) {
                g_00a2fa00[idx].field0 = val | 0x20;
                val &= 0x140081;
                if (val != 0x140081 && val != 0x40001 && val != 0x100080 &&
                    val != 0x40080 && val != 0x100001)
                    g_00a2fa00[idx].field0 &= 0xffebff7e;
            }
        }
        for (i = 0; i < count; i++)
            g_00a2fa00[((short *)buf)[i]].field0 &= 0xffffffdf;
    }
}
