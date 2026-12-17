#include <stdio.h>
#include <string.h>
/* probes/r_484d50/cand.c -- Clean C reconstruction of 0x00484d50
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00484d50 (TU 83, 178 B code / 192 B span).
 * - __fastcall(self=ecx, idx=edx, src, count, clampByte). Ensures table
 *   allocated, fills 64 shorts, writes 0 at table+0x80.
 */
extern short * __fastcall fn_493910(void *self);

typedef struct Obj484d50 {
    struct Obj484d50Head *head;
    char pad04[0x0C];
    int field10;
    char pad14[0x2C];
    short *tables[1];
} Obj484d50;

typedef struct Obj484d50Head {
    void (__fastcall *fn0)(Obj484d50 *self);
    char pad04[0x10];
    int field14;
    int field18;
} Obj484d50Head;

void __fastcall t_484d50(Obj484d50 *self, int idx, int *src, int count, int clampByte)
{
    int i;
    int v;
    int c;

    if (self->field10 != 100) {
        self->head->field14 = 0x12;
        self->head->field18 = self->field10;
        self->head->fn0(self);
    }

    if (self->tables[idx] == 0) {
        self->tables[idx] = fn_493910(self);
    }

    i = 0;
    do {
        c = count;
        v = (c * *src + 50) / 100;
        if (v <= 0) v = 1;
        if (v > 0x7fff) v = 0x7fff;
        if (clampByte != 0) {
            if (v > 0xff) v = 0xff;
        }
        *(short *)((char *)self->tables[idx] + i) = (short)v;
        src++;
        i += 2;
    } while (i < 0x80);

    *(int *)((char *)self->tables[idx] + 0x80) = 0;
}
