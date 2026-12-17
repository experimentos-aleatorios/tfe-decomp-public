/*
 * src/g00/t_40d350.c -- Clean C reconstruction of 0x0040d350 (829 B code / 832 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040d350..0x0040d690 (TU 0, GAME region).
 * - Signature: void __fastcall t_40d350(Ent40D350 *self, int delta, int mask, int idx)
 *   (matches all 5 verified callers: t_40bd30, t_40fce0, t_4104b0, t_4327b0, t_449000).
 * - Semantics: Applies animation pose interpolation (or direct snap copy when
 *   thresh == 0 or delta >= thresh) across self->ptr24[idx]->count skeleton nodes
 *   from the 3-short keyframe buffer g_00a69160 into each active node's rotation
 *   (field48/4a/4c) or position (field40/42/44) triplet, masked by self->wordsF0[i]
 *   and skipping deltas >= 0x8000 (wraparound guard).
 * - Compiler forensics: Solved via tools/tfe/c2_expr_xray.py (0x409dac / 0x408d58 /
 *   0x4053bf). In Pass 1, binding *pSrc to `short v` equalizes LEAF_COUNT with
 *   `obj->field4c`/`field44`; in Pass 2, scoping `wCur` after hoisted Loop-1 locals
 *   crosses the C1 sym-ID Bit-9 boundary (f28 >= 0x200 while wTgt < 0x200), winning
 *   all 6/6 ADD HASH16_TIEBREAK decisions cleanly.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 829 B code / 832 B span, 0 differing bytes, relocs=2, 0 /W3 warnings,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <assert.h>
#include <errno.h>

typedef struct Obj40D350 {
    unsigned char pad00[0x20];
    struct Obj40D350 *field20;
    unsigned char pad24[0x1c];
    short field40;
    short field42;
    short field44;
    short pad46;
    short field48;
    short field4a;
    short field4c;
    short pad4e;
} Obj40D350;

typedef struct Ptr24Entry {
    unsigned char pad0[4];
    unsigned char count;
} Ptr24Entry;

typedef struct Ent40D350 {
    unsigned char pad000[0x20];
    Obj40D350 *field20;
    Ptr24Entry *ptr24[3];
    Obj40D350 *arr30[48];
    short wordsF0[48];
    unsigned char pad150[0xFC];
    unsigned int flags24c;
    unsigned char pad250[0x20];
    int thresh270[3];
    unsigned char pad27c[0x60];
    short field2dc;
    unsigned char pad2de[0x2c];
    unsigned char byte30a;
} Ent40D350;

extern short g_00a69160[];

static __inline void interpField(short *tgt, short *dst, int w0, int w1)
{
    if (abs(*dst - *tgt) < 0x8000)
        *dst = (short)((*dst * w0 + *tgt * w1) / 1024);
}

void __fastcall t_40d350(Ent40D350 *self, int delta, int mask, int idx)
{
    int wTgt;
    int thresh;

    if (idx == 0) delta -= self->field2dc;

    if (idx == 0 && (self->flags24c & 0x1000)) thresh = 0;
    else thresh = self->thresh270[idx];

    if (idx == 1 && self->byte30a == 0) {
        if (self->flags24c & 0x1000) thresh = 0;
        else thresh = self->thresh270[0];
    }

    if (thresh != 0 && delta < thresh) {
        int i;
        short *pSrc;
        Obj40D350 *obj;
        short w;
        int wCur;
        wTgt = (delta << 10) / thresh;
        i = 0;
        wCur = 0x400 - wTgt;
        if (self->ptr24[idx]->count > 0) {
            pSrc = g_00a69160 + 2;
            do {
                obj = self->arr30[i];
                if (obj != 0) {
                    w = self->wordsF0[i];
                    if ((mask & w) == 0) {
                        if (idx != 0 && obj != self->field20) {
                            if ((w & 2) == 0) {
                                interpField(&pSrc[-2], &obj->field48, wCur, wTgt);
                                interpField(&pSrc[-1], &obj->field4a, wCur, wTgt);
                                { short v = *pSrc; interpField(&v, &obj->field4c, wCur, wTgt); }
                            }
                        } else if ((w & 0x20) == 0) {
                            if (idx != 1 || self->byte30a != 0) {
                                interpField(&pSrc[-2], &obj->field40, wCur, wTgt);
                                interpField(&pSrc[-1], &obj->field42, wCur, wTgt);
                                { short v = *pSrc; interpField(&v, &obj->field44, wCur, wTgt); }
                            }
                        }
                    }
                }
                i++;
                pSrc += 3;
            } while (i < (int)self->ptr24[idx]->count);
        }
    } else {
        short *pWord;
        Obj40D350 **pObj;
        short *pSrc;
        int i;
        i = 0;
        if (self->ptr24[idx]->count > 0) {
            pSrc = g_00a69160;
            pWord = self->wordsF0;
            pObj = self->arr30;
            for (;;) {
                Obj40D350 *obj = *pObj;
                if (obj != 0 && (mask & *pWord) == 0) {
                    if (idx != 0 && obj != self->field20) {
                        *(int *)&obj->field48 = *(int *)pSrc;
                        obj->field4c = pSrc[2];
                    } else if ((*pWord & 0x20) == 0) {
                        if (idx != 1 || self->byte30a != 0) {
                            *(int *)&obj->field40 = *(int *)pSrc;
                            obj->field44 = pSrc[2];
                        }
                    }
                }
                i++;
                pObj++;
                pWord++;
                pSrc += 3;
                if (i >= (int)self->ptr24[idx]->count) break;
            }
        }
    }
}
