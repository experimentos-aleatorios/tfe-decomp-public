#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES:
 * Target: PC.EXE VA 0x00421dd0..0x0042227f (1187 B code, 1200 B span, TU 12).
 * MSVC 5.0 SP3 /Gr /O2. EDI scans the action table, EBP counts hits, EBX
 * holds the original parameter, and byteParam is the only stack home.
 * NOTE(2): field 0x2e9 aliases the high byte of the 0x2e8 flag word;
 * a union gives both word and byte forms. The three shared tails (clear 0,
 * clear 1, and bare epilogue) are reached by gotos in target order.
 */
typedef struct Sub2C {
    unsigned char bytes[0x100];
} Sub2C;

typedef union FlagWord {
    unsigned short all;
    struct {
        unsigned char lo;
        unsigned char hi;
    } b;
} FlagWord;

typedef struct Entity {
    unsigned char pad0[0x18];
    struct Entity *next;            /* 0x18 */
    unsigned char pad1c[0x2c - 0x1c];
    Sub2C *sub2C;                   /* 0x2c */
    unsigned char pad30[0x24c - 0x30];
    unsigned int flags24c;          /* 0x24c */
    unsigned int flags250;          /* 0x250 */
    unsigned char pad254[0x294 - 0x254];
    unsigned int field294;          /* 0x294 */
    unsigned char pad298[0x2e8 - 0x298];
    FlagWord flags;                 /* 0x2e8 */
    unsigned char pad2ea[0x2f2 - 0x2ea];
    unsigned char field2f2;         /* 0x2f2 */
    unsigned char pad2f3[0x305 - 0x2f3];
    unsigned char field305;         /* 0x305 */
    unsigned char pad306[0x309 - 0x306];
    unsigned char field309;         /* 0x309 */
    unsigned char field30a;         /* 0x30a */
} Entity;

extern short g_004b3378[4];
extern short g_004b3380[4];
extern Entity *g_004c6560;

extern void * __fastcall fn_409e00(Entity *self, int idx, int zero);
extern int __fastcall fn_4201e0(int a);
extern int __fastcall fn_4204e0(Entity *p);
extern int __fastcall fn_420510(Entity *p);
extern void __fastcall fn_4206f0(Entity *p);
extern void __fastcall fn_420880(Entity *self, short *table, short arg);
extern void __fastcall fn_4208d0(Entity *self);
extern void __fastcall fn_420cf0(Entity *self);
extern int __fastcall fn_420ee0(Entity *self, int param);
extern void __fastcall fn_4210b0(Entity *self, unsigned char flag);
extern int __fastcall fn_4212c0(Entity *self);
extern int __fastcall fn_4213d0(Entity *self);
extern int __fastcall fn_4215c0(Entity *self, int param);
extern int __fastcall fn_421790(Entity *self);
extern int __fastcall fn_421820(Entity *self);
extern int __fastcall fn_421900(Entity *self, unsigned char param);

void __fastcall t_421dd0(Entity *self, int param)
{
    unsigned char byteParam;
    unsigned char callFlag;
    short table[4];

    byteParam = (unsigned char)fn_4212c0(self);
    if (fn_4215c0(self, param))
        goto finish;

    if (self->flags.all & 0x800) {
        if (!(self->field294 & 0x10)) {
            if (self->field30a)
                goto finish;
            if (self->field309)
                goto finish;
            if (self->field305 == 4 || self->field305 == 2 || self->field305 == 3)
                goto finish;
            if (fn_420510(self)) {
                if (self->flags24c & 0x80000) {
                    if (fn_421790(self)) {
                        fn_420cf0(self);
                        return;
                    }
                }
            }
            if (fn_421900(self, 1))
                goto finish;
        }
    }

    self->flags.all |= 0x800;
        if (self->flags.all & 0x100) {
            if (!(self->flags24c & 0x100))
                fn_4210b0(self, 1);
            else
                fn_420cf0(self);
            self->flags.all = (unsigned short)((self->flags.all & 0xfeff) | 0x0200);
            return;
        }
        if (self->flags.all & 0x200) {
            if (!(self->flags24c & 0x100))
                fn_4210b0(self, 1);
            else
                fn_420cf0(self);
            self->flags.all = (unsigned short)((self->flags.all & 0xfdff) | 0x0400);
            return;
        }
        if (self->flags.all & 0x400) {
            if (!(self->flags24c & 0x100))
                fn_4210b0(self, 1);
            else
                fn_420cf0(self);
            fn_4210b0(self, 1);
            self->flags.all &= 0xfbff;
            return;
        }

    {
        short count;
        short *scan;

        count = 0;
        scan = g_004b3378;
    scan_loop:
        {
            void *r = fn_409e00(self, *(unsigned char *)((unsigned char *)self->sub2C + (unsigned int)(short)*scan), 0);
            if (r) {
                if (param > 250) {
                    unsigned short limit = *(unsigned short *)((unsigned char *)r + 6);
                    if (limit <= param)
                        goto scan_next;
                    table[count] = *scan;
                } else {
                    table[count] = *scan;
                }
                count++;
            }
        }
    scan_next:
        scan++;
        if ((int)scan < (int)g_004b3380)
            goto scan_loop;

        if (count == 0) {
            int half;

            if (fn_4204e0(self))
                goto clear_false;
            half = (unsigned char)byteParam >> 1;
            if (fn_4201e0(0xff) > half) {
                if (fn_420510(self)) {
                    if (self->flags24c & 0x80000) {
                        if (fn_421790(self)) {
                            fn_420cf0(self);
                            return;
                        }
                    }
                }
                fn_4206f0(self);
                return;
            }

            if (self->next->flags.b.lo & 0x20) {
                if (fn_4201e0(0xff) > half)
                    goto clear_false;
                if (self->field2f2 != 6 && self->field2f2 != 0x13) {
                    fn_4208d0(self);
                    return;
                }
                if (fn_4201e0(0x40)) {
                    fn_4208d0(self);
                    return;
                }
                if (fn_420ee0(self, param)) {
                    if (g_004c6560->field2f2 > 1) {
                        if (self->field2f2 == 6) {
                            self->flags.b.hi |= 1;
                            return;
                        }
                    }
                }
            } else {
                if (self->field2f2 != 6 && self->field2f2 != 0x13) {
                    fn_4208d0(self);
                    return;
                }
                if (fn_4201e0(0x40)) {
                    fn_4208d0(self);
                    return;
                }
                if (fn_420ee0(self, param)) {
                    if (g_004c6560->field2f2 > 1) {
                        self->flags.b.hi |= 1;
                        return;
                    }
                }
            }

            if (self->field2f2 != 6 && self->field2f2 != 0x13)
                goto finish;
            {
                int div = (unsigned char)byteParam / fn_4213d0(self);
                if (fn_4201e0(0xff) >= div)
                    goto finish;
                if (fn_420ee0(self, param)) {
                    if (g_004c6560->field2f2 > 1) {
                        self->flags.b.hi |= 1;
                        return;
                    }
                }
            }
            goto finish;
        }

        {
            unsigned short flags;

            flags = self->flags.all;
            if (!(flags & 0x20) && !(flags & 0x80)) {
                if (!(flags & 0x1f) && !(flags & 0x80)) {
                    if (fn_4204e0(self)) {
                        fn_4210b0(self, 1);
                        return;
                    }
                    if (fn_421900(self, 1))
                        goto finish;
                    goto action2;
                }
                if ((flags & 0x1f) && !(self->next->flags.b.lo & 0x20)) {
                    if (fn_4204e0(self)) {
                        fn_4210b0(self, 1);
                        return;
                    }
                    if (fn_421900(self, 1))
                        goto finish;
                    goto action1;
                }
                if ((flags & 0x1f) && (self->next->flags.b.lo & 0x20)) {
                    if (fn_4204e0(self)) {
                        fn_4210b0(self, 1);
                        return;
                    }
                    goto action2;
                }
                goto finish;
            }
        }
        if (fn_421820(self))
            goto action1;
        if (fn_421900(self, 1))
            goto finish;
        goto clear_false;
    action1:
        if (fn_4201e0(8)) {
            fn_420880(self, table, (short)count);
            return;
        }
        fn_4208d0(self);
        return;
    action2:
        if (fn_4201e0(8)) {
            fn_420880(self, table, (short)count);
            return;
        }
        fn_4208d0(self);
        return;
    }

clear_false:
    callFlag = 0;
    goto common_call;

common_call:
    fn_4210b0(self, callFlag);

finish:
    return;
}
