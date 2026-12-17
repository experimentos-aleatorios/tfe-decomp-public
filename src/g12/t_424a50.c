/*
 * probes/r_424a50/cand.c -- Clean C reconstruction of 0x00424a50 (128 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00424a50..0x00424ad0 (TU 12), __fastcall, ret 0x8.
 * - Signature: void __fastcall t_424a50(int unused_ecx, void *out_obj, int unused_stack, int code)
 *   ECX unused on entry, EDX=out_obj -> ESI, code at [esp+8].
 * - Decodes b0=code&0xFF, b1=(code>>8)&0xFF, b2=(code>>16)&0xFF.
 * - Checks g_00a30b5c[b2] and slot at entry+0x30+b0*4; initializes out_obj on success.
 */

#include <stddef.h>

extern int *g_00a30b5c[];
extern int __fastcall fn_418dd0(void);

typedef struct Obj424a50 {
    short word0;      /* 0x00 */
    short pad02;      /* 0x02 */
    short word4;      /* 0x04 */
    short word6;      /* 0x06 */
    int *ptr8;        /* 0x08 */
    int dwordC;       /* 0x0C */
    char pad10[0x0C]; /* 0x10..0x1B */
    short word1C;     /* 0x1C */
    short word1E;     /* 0x1E */
    short word20;     /* 0x20 */
    char pad22[0x1C]; /* 0x22..0x3D */
    short word3E;     /* 0x3E */
} Obj424a50;

void __fastcall t_424a50(int unused_ecx, void *out_obj, int unused_stack, int code)
{
    Obj424a50 *o;
    int b0;
    int b1;
    int b2;
    int *entry;

    (void)unused_ecx;
    (void)unused_stack;

    o = (Obj424a50 *)out_obj;
    b0 = code & 0xFF;
    code >>= 8;
    b1 = code & 0xFF;
    b2 = (code >> 8) & 0xFF;

    entry = g_00a30b5c[b2];
    if (entry != 0) {
        if (*(int *)((char *)entry + b0 * 4 + 0x30) != 0) {
            o->word0 = 0x2F;
            o->ptr8 = g_00a30b5c[b2];
            o->dwordC = 0;
            o->word4 = (short)b0;
            o->word6 = (short)b1;
            o->word3E = 0x64;
            o->word1C = 0;
            o->word1E = (short)(fn_418dd0() & 0xFFF);
            o->word20 = (short)(fn_418dd0() & 0xFFF);
        }
    }
}