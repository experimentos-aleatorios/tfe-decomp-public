/* PORT NOTES:
 * Target: PC.EXE VA 0x004480c0 (1118 B code / 1120 B span), TU 24, GAME.
 * int __fastcall t_4480c0(Obj4480c0 *self, int action): sparse switch over
 * action (3..100) that drives the object's animation / movement state.
 * Cases 3 and 33 enter the same animation block through two separate
 * statements (the jump table has two slots for it).  The block scans the
 * animation list at self+0x32 and, when the scan completes, tests whether
 * the object is close to the target cell before notifying.
 * g_004c6558 selects a "return 1" result for the movement cases.
 * The common tail clears flags28 bit 0x04000000 and notifies 0x25.
 */
#include <stddef.h>
#include <stdlib.h>
#pragma intrinsic(abs)

typedef struct AnimInfo {
    unsigned int field0;       /* 0x00 */
    unsigned char pad4[3];     /* 0x04 */
    unsigned char flags7;      /* 0x07 */
    unsigned char pad8[2];
    short fieldA;
    short fieldC;
    unsigned char padE[22];
} AnimInfo;

typedef struct Obj4480c0 {
    void *field0;              /* 0x00 */
    char pad4[8];
    short fieldC;              /* 0x0c */
    short fieldE;              /* 0x0e */
    short field10;             /* 0x10 */
    short field12;             /* 0x12 */
    char pad14[6];
    short field1A;             /* 0x1a */
    short field1C;             /* 0x1c */
    char pad1E[6];
    unsigned int flags24;      /* 0x24 */
    unsigned int flags28;      /* 0x28 */
    unsigned char pad2C;
    unsigned char field2D;     /* 0x2d */
    unsigned char field2E;     /* 0x2e */
    unsigned char field2F;     /* 0x2f */
    char pad30[2];
    unsigned short arr32[1];   /* 0x32 */
} Obj4480c0;

typedef struct Link0 {
    char pad0[8];
    void *field8;
} Link0;

typedef struct Link8 {
    char pad0[4];
    int field4;
} Link8;

extern AnimInfo *g_00a2fa00;
extern int g_00a2f0c0;
extern int g_00a2f0c4;
extern short g_00a5c662;
extern int g_004c6538;
extern short g_004c6558;
extern unsigned int *g_004b5c58;

extern void __fastcall fn_40feb0(Obj4480c0 *self, int n);
extern void __fastcall fn_410040(Obj4480c0 *self);
extern void __fastcall fn_4100f0(Obj4480c0 *self, int v);
extern void __fastcall fn_410e50(Obj4480c0 *self, int v);
extern void __fastcall fn_410e70(Obj4480c0 *self);
extern void __fastcall fn_418ae0(void *obj, int flags, int extra);
extern void __fastcall fn_41ae10(int p);
extern int __fastcall fn_448000(Obj4480c0 *self, short *field, short val,
                                short delta, short limit);

int __fastcall t_4480c0(Obj4480c0 *self, int action)
{
    int p;
    int count;
    unsigned char total;

    p = action;
    switch (p - 3) {
    case 0:
        goto anim_body;
    case 30:
    anim_body:
        if ((self->flags24 & 0x40u) == 0) {
            goto tail_1a2;
        }
        count = 3;
        total = self->field2D;
        if (total != 0) {
            for (count = 0; count < self->field2D; count++) {
                if (g_00a2fa00[self->arr32[count]].flags7 & 0x20) {
                    break;
                }
            }
        }
        while (count == self->field2D) {
            if (p == 0x21
                || abs(self->field2E - g_00a2f0c0) >= 3
                || abs(self->field2F - g_00a2f0c4) >= 3
                || abs(self->fieldE + g_00a5c662) >= 0x200) {
                break;
            }
            fn_410040(self);
            fn_410e50(self, g_004c6538);
            goto tail_1a2;
        }
        if (count == self->field2D) {
            fn_410e50(self, g_004c6538);
            goto tail_1a2;
        }
        fn_410e70(self);
        if (((Link8 *)((Link0 *)self->field0)->field8)->field4 != 0) {
            fn_4100f0(self, g_004c6538);
        }
        goto tail_1a2;

    tail_1a2:
        if ((self->flags28 & 0x04000000u) != 0) {
            self->flags28 &= ~0x04000000u;
            fn_418ae0(self, 0x25, 0);
        }
        return 0;

    case 3:
        fn_40feb0(self, 0);
        goto tail_1a2;
    case 4:
        fn_40feb0(self, 1);
        goto tail_1a2;
    case 63:
        fn_40feb0(self, 2);
        goto tail_1a2;
    case 74:
        fn_40feb0(self, 3);
        goto tail_1a2;
    case 85:
        fn_40feb0(self, 6);
        goto tail_1a2;
    case 96:
        fn_40feb0(self, 7);
        goto tail_1a2;
    case 97:
        fn_41ae10(0);
        goto tail_1a2;
    case 47:
        fn_448000(self, &self->fieldC, self->field12, -16, 0x180);
        goto tail_1a2;
    case 48:
        fn_448000(self, &self->fieldC, self->field12, 16, 0x180);
        goto tail_1a2;
    case 49:
        fn_448000(self, &self->field10, self->field1A, -16, 0x180);
        goto tail_1a2;
    case 50:
        fn_448000(self, &self->field10, self->field1A, 16, 0x180);
        goto tail_1a2;
    case 51:
        fn_448000(self, &self->fieldE, self->field1C, 16, 0x180);
        goto tail_1a2;
    case 52:
        fn_448000(self, &self->fieldC, self->field12, -16, 0);
        goto check_g;
    case 53:
        fn_448000(self, &self->fieldC, self->field12, 16, 0);
        goto check_g;
    case 54:
        fn_448000(self, &self->field10, self->field1A, -16, 0);
        goto check_g;
    case 55:
        fn_448000(self, &self->field10, self->field1A, 16, 0);
        goto check_g;
    case 56:
        fn_448000(self, &self->fieldE, self->field1C, 16, 0);
        goto check_g;
    case 57:
        fn_448000(self, &self->fieldE, self->field1C, -16, 0x180);
        goto tail_1a2;
    case 58:
        fn_448000(self, &self->fieldE, self->field1C, -16, 0);
        goto check_g;
    case 59:
        fn_448000(self, &self->fieldC, self->field12, -8, 0xC0);
        goto tail_1a2;
    case 60:
        fn_448000(self, &self->fieldC, self->field12, 8, 0xC0);
        goto tail_1a2;
    case 61:
        fn_448000(self, &self->fieldE, self->field1C, -4, 0x180);
        goto tail_1a2;
    case 92:
        fn_448000(self, &self->fieldC, self->field12, -48, 0);
        goto check_g;
    case 93:
        fn_448000(self, &self->fieldC, self->field12, 48, 0);
        goto check_g_tail;
    case 94:
        fn_448000(self, &self->field10, self->field1A, -48, 0);
        goto check_g;
    case 95:
        fn_448000(self, &self->field10, self->field1A, 48, 0);
        goto check_g_tail;

    check_g:
        if (g_004c6558 == 1 || g_004c6558 == 2) {
            goto ret_one;
        }
        return 0;

    check_g_tail:
        if (g_004c6558 == 1 || g_004c6558 == 2) {
            goto ret_one;
        }
        return 0;

    ret_one:
        return 1;

    case 36:
        *g_004b5c58 &= ~0x1000u;
        return 0;

    default:
        goto tail_1a2;
    }
}
