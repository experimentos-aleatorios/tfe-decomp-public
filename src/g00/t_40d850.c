/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040d850 (TU 0, GAME region), 1170 B code / 1184 B span.
 * - __fastcall: ecx=obj, edx=threshold.  Pulls the next command record via
 *   fn_40d7e0 and dispatches on the command id with a dense switch.
 * - Arms ordered to mirror the target block layout; 27/87 share one body.
 * - Compiler: MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */
#include <stdlib.h>
#pragma intrinsic(abs)

typedef struct AnimInfo {
    unsigned int field0;
    unsigned char pad4[0x20];
} AnimInfo;

typedef struct SubCtx {
    void **entries;             /* +0x00 */
    void *ctx;                  /* +0x04 */
    unsigned char pad8[0x14];
    short idx;                  /* +0x1c */
    unsigned char pad1e[3];
    unsigned char f21;          /* +0x21 */
} SubCtx;

typedef struct Inner {
    SubCtx *sub;                /* +0x00 */
    unsigned char pad4[4];
    SubCtx *sub2;               /* +0x08 */
    unsigned char padC;
    unsigned char fD;           /* +0x0d  */
    unsigned char padE[0x1c];
    short f2A;                  /* +0x2a */
    short f2C;                  /* +0x2c */
} Inner;

typedef struct Obj {
    Inner *inner;               /* +0x00 */
    unsigned char pad4[8];
    short fC;                   /* +0x0c */
    short fE;                   /* +0x0e */
    short f10;                  /* +0x10 */
    unsigned char pad12[0xe];
    void *f20;                  /* +0x20 */
    unsigned char pad24[4];
    unsigned int flags28;       /* +0x28 */
    unsigned char f2C;          /* +0x2c */
    unsigned char f2D;          /* +0x2d */
    unsigned char f2E;          /* +0x2e */
    unsigned char f2F;          /* +0x2f */
    unsigned char pad30[2];
    unsigned short f32[2];      /* +0x32 */
} Obj;

extern AnimInfo *g_00a2fa00;
extern short g_00a36632;
extern short g_00a5c662;
extern int g_00a2f0c0;
extern int g_00a2f0c4;

extern int __fastcall fn_40d7e0(void *ctx, short *idx, int threshold,
                               short *outLimit, short *out0, short *out1);
extern void __fastcall fn_40c600(void *entry, short *out);
extern void __fastcall fn_40c7d0(Obj *obj);
extern void __fastcall fn_40fc40(Obj *obj, int x);
extern void __fastcall fn_41ae10(int x);
extern int __fastcall fn_4201c0(int x);
extern void *__fastcall fn_424b60(void *obj, int type, int a, int b);
extern void __fastcall fn_42e740(int slot, int type, int a, int b);

void __fastcall t_40d850(Obj *obj, int threshold)
{
    short out1, out0, outLimit;
    short cmd[4], cmd2[4], v6[3];
    SubCtx *sub;
    int count;

    sub = obj->inner->sub2;

    count = 4;

    while (fn_40d7e0(sub->ctx, &sub->idx, threshold, &outLimit, &out0, &out1)) {
        switch (out0) {
        case 1:
        case 2:
            if (out1 != 0) {
                if (abs((int)obj->f2E - g_00a2f0c0) < 6
                    && abs((int)obj->f2F - g_00a2f0c4) < 6
                    && abs((int)obj->fE + (int)g_00a5c662) < 0x200) {
                    if (out0 == 1)
                        fn_42e740((int)out1, 0x2666, 1, (int)obj);
                    else
                        fn_42e740((int)out1, 0x2666, 2, 0);
                }
            }
            break;
        case 14:
        case 40:
            sub->f21 = (unsigned char)(out1 + 1);
            break;
        case 11:
            obj->flags28 |= 0x08000000;
            break;
        case 12:
            obj->flags28 &= ~0x08000000;
            break;
        case 27:
        case 87:
            {
                void **entry = &sub->entries[(short)out1];
                if (*entry != 0) {
                    int i;
                    fn_40c600(*entry, v6);
                    for (i = 0; i < count; i++) {
                        cmd[0] = (short)(v6[0] + (short)(i ? fn_4201c0(0x7f) : 0));
                        cmd[1] = v6[1];
                        cmd[2] = (short)(v6[2] + (short)(i ? fn_4201c0(0x7f) : 0));
                        cmd[3] = (short)count;
                        fn_424b60(cmd, 7, (int)obj->f20, i << 13);
                    }
                }
                if (out0 == 27)
                    fn_41ae10(0);
            }
            break;
        case 31:
            if (out1 < g_00a36632)
                g_00a2fa00[(short)out1].field0 |= 0x800;
            break;
        case 33:
            if (out1 < g_00a36632) {
                if (obj->f2D != 2) {
                    obj->f32[obj->f2D] = out1;
                    obj->f2D++;
                }
            }
            break;
        case 55:
            obj->inner->fD = 3;
            obj->inner->f2A = out1;
            break;
        case 57:
            obj->inner->fD = 1;
            obj->inner->f2A = out1;
            break;
        case 58:
            obj->inner->fD = 2;
            obj->inner->f2A = out1;
            break;
        case 42:
            obj->inner->fD = (unsigned char)count;
            break;
        case 43:
            obj->inner->fD = 5;
            break;
        case 80:
            cmd2[3] = out1;
            cmd2[0] = -obj->fC;
            cmd2[1] = obj->fE;
            cmd2[2] = obj->f10;
            fn_424b60(cmd2, 3, 0x404040, 0);
            break;
        case 81:
            obj->flags28 |= 0x04000000;
            break;
        case 82:
            obj->f2C &= 0xFE;
            break;
        case 72:
            if (out1 < g_00a36632) {
                AnimInfo *ai = &g_00a2fa00[(short)out1];
                if (!(ai->field0 & 0x8000))
                    ai->field0 &= ~0x4000;
            }
            break;
        case 73:
            if (out1 < g_00a36632) {
                AnimInfo *ai = &g_00a2fa00[(short)out1];
                if (!(ai->field0 & 0x8000))
                    ai->field0 &= ~0x1000;
            }
            break;
        case 74:
            if (obj->f2D != 0) {
                AnimInfo *ai = &g_00a2fa00[obj->f32[0]];
                if (!(ai->field0 & 0x8000))
                    ai->field0 &= ~0x4000;
            }
            break;
        case 75:
            if (obj->f2D != 0) {
                AnimInfo *ai = &g_00a2fa00[obj->f32[0]];
                if (!(ai->field0 & 0x8000))
                    ai->field0 &= ~0x1000;
            }
            break;
        case 93:
            fn_424b60(obj, 11, 11, ((int)obj->inner->f2C << 16) + (int)out1);
            break;
        case 94:
            fn_424b60(obj, 11, 9, ((int)obj->inner->f2C << 16) + (int)out1);
            break;
        case 89:
            fn_40fc40(obj, outLimit);
            fn_40c7d0(obj);
            return;
        default:
            break;
        }

    }
}
