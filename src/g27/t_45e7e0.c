#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * probes/r_45e7e0/cand.c
 */
typedef struct Obj45e7e0 {
    char pad0[0x10];
    unsigned int field_10;
    char pad14[0x0c];
    int field_20;
} Obj45e7e0;

extern int g_00a89300;
extern int __fastcall fn_4635f0(Obj45e7e0 *p);

int __fastcall t_45e7e0(Obj45e7e0 *self)
{
    int result;
    if (self == 0)
        return 0;
    if (self->field_10 > 8)
        return 0;
    if (self->field_20 == 0)
        return 0;
    if (self->field_20 == 1)
        result = fn_4635f0(self);
    self->field_20--;
    g_00a89300--;
    return result;
}
