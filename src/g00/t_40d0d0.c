/*
 * probes/r_40d0d0/READABLE.c -- Clean C reconstruction of 0x0040d0d0 (180 B code / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040d0d0..0x0040d18f (TU 0, GAME region).
 * - __fastcall: ecx=self, edx=value. 3 ret exits. FPO, no frame.
 * - Searches unsigned short table at self+0x0c for interval containing value,
 *   interpolates via fn_40d690(quot, first, second), dispatches to
 *   fn_40d190/fn_40d270 based on self+0x08 bit 7.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int __fastcall fn_40d690(int quot, int first, int second);
extern void __fastcall fn_40d190(void *self, int b, int a, int r);
extern void __fastcall fn_40d270(void *self, int b, int a, int r);

typedef struct Obj40d0d0 {
    unsigned char pad0[2];
    unsigned char count;        /* +0x02 */
    unsigned char pad3[5];
    unsigned char flags;        /* +0x08 */
    unsigned char pad9[3];
    unsigned short *table;      /* +0x0c */
    unsigned char pad10[8];
    unsigned char *pairs;       /* +0x18 */
    int arr1c[1];               /* +0x1c */
    int arr20[1];               /* +0x20 */
} Obj40d0d0;

void __fastcall t_40d0d0(Obj40d0d0 *self, int value)
{
    int i;
    for (i = 0; i < (int)self->count - 1; i++) {
        if ((int)self->table[i] <= value) {
            if ((int)self->table[i + 1] >= value) {
                    unsigned char *arr;
                    int second;
                    int first;
                    int low;
                    int high;
                    int r;

                    arr = self->pairs + i * 2;
                    second = (int)self->pairs[i * 2 + 1];
                    first = (int)arr[0];
                    low = (int)self->table[i];
                    high = (int)self->table[i + 1];
                    r = fn_40d690(((value - low) << 10) / (high - low), first, second);
                    if (self->flags & 0x80)
                        fn_40d190(self, self->arr1c[i], self->arr20[i], r);
                    else
                        fn_40d270(self, self->arr1c[i], self->arr20[i], r);
                    return;
                }
            }
    }
}
