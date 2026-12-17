/*
 * src/g26/t_44ffa0.c -- Clean C reconstruction of 0x0044ffa0 (1,220 B code / 1,232 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044ffa0..0x00450470 (TU 26).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: Aim/camera state step for one object slot. Resolves the input
 *   entry from obj->f170, tracks global aim mode (g_00a371dc / g_00a371de),
 *   computes desired rotation/offset for the slot, handles mode 0x82 completion,
 *   and snaps current coordinates onto targets once all three axes are within
 *   tolerance.
 * - Verification: 1,232/1,232 B, 0 differing bytes, 35 relocs, /W3 0 warnings,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */
#include <stdlib.h>

#pragma intrinsic(abs)

typedef struct ValueOwner {
    char pad00[0x20];
    int  field20;
    char pad24[0x60 - 0x24];
    void *field60;
    char pad64[0x200 - 0x64];
    int  field200;
    int  field204;
    int  field208;
    char pad20c[0x29c - 0x20c];
    short field29c;
    short field29e;
    char pad2a0[0x304 - 0x2a0];
    unsigned char field304;
} ValueOwner;

typedef struct R44ffa0Obj {
    short cur0;             /* +0x00 */
    short cur1;             /* +0x02 */
    short cur2;             /* +0x04 */
    char  pad06[2];
    short val8;             /* +0x08 */
    short valA;             /* +0x0a */
    short valC;             /* +0x0c */
    char  pad0E[2];
    short val10;            /* +0x10 */
    short val12;            /* +0x12 */
    short val14;            /* +0x14 */
    char  pad16[2];
    short tgt18;            /* +0x18 */
    short tgt1A;            /* +0x1a */
    short tgt1C;            /* +0x1c */
    char  pad1E[0x130 - 0x1E];
    int   field130;         /* +0x130 */
    int   shift134;         /* +0x134 */
    char  pad138[0x154 - 0x138];
    short flags154;         /* +0x154 */
    char  pad156[0x160 - 0x156];
    short f160;             /* +0x160 */
    short f162;             /* +0x162 */
    short f164;             /* +0x164 */
    char  pad166[2];
    short f168;             /* +0x168 */
    short f16a;             /* +0x16a */
    short f16c;             /* +0x16c */
    char  pad16e[2];
    unsigned char f170;     /* +0x170 */
    unsigned char f171;     /* +0x171 */
    short f172;             /* +0x172 */
    short f174;             /* +0x174 */
    short f176;             /* +0x176 */
} R44ffa0Obj;

extern unsigned char *g_00a31f90;
extern ValueOwner *g_004c6560;
extern short g_00a371dc;
extern short g_00a371de;

extern int   __fastcall fn_40cb00(ValueOwner *owner, int flag);
extern short __fastcall fn_40cff0(int x);
extern short __fastcall fn_40d010(int x);
extern short __fastcall fn_41ad00(ValueOwner *owner);
extern int   __fastcall fn_41ae40(int x);
extern int   __fastcall fn_41ae90(int dx, int dy);

void __fastcall t_44ffa0(R44ffa0Obj *obj)
{
    unsigned char *base;
    unsigned char *entry;
    ValueOwner *owner;
    int shift;
    int dx, dy;
    short t18, t1a, t1c;

    base = g_00a31f90;
    owner = g_004c6560;
    if (!(obj->flags154 & 0x1000))
        return;

    entry = base + obj->f170 * 28 + 0x10;
    if (!(*entry & 1))
        return;

    if (g_00a371dc < 0x80) {
        g_00a371de = g_00a371dc;
        if (*entry & 0x80) {
            g_00a371dc = 0x80;
            obj->field130 = 0;
            obj->shift134 = 16;
        } else {
            g_00a371dc = 0x81;
        }
    }

    if (obj->flags154 & 0x2000) {
        if (*entry & 0x80) {
            g_00a371dc = 0x82;
            obj->field130 = 0;
            obj->shift134 = 16;
        } else {
            g_00a371dc = g_00a371de;
            obj->field130 = 5;
            obj->shift134 = 2;
            obj->flags154 &= 0x8fff;
            return;
        }
    }

    if (g_00a371dc == 0x80 || g_00a371dc == 0x81 || g_00a371dc == 0x83) {
        if (obj->f174 != 0) {
            switch (obj->f171) {
            case 0: shift = 0x4000; break;
            case 1: shift = 0x2000; break;
            case 2: shift = 0; break;
            case 3: shift = -0x2000; break;
            case 4: shift = -0x4000; break;
            case 5: shift = -0x6000; break;
            case 6: shift = 0x8000; break;
            case 7: shift = 0x6000; break;
            }
            obj->f172 = (short)(shift - 0x4000);
            if (*(short *)entry & 0x100) {
                shift += (int)fn_41ad00(owner) + 0x8000;
                obj->f172 = (short)(shift - 0x4000);
            }
            if (*(short *)entry & 0x200) {
                g_00a371dc = 0x83;
                obj->flags154 |= 0x4000;
                return;
            }
            obj->tgt18 = (short)(((int)fn_40cff0(shift) * obj->f174 >> 14)
                                + (owner->field200 >> 8));
            obj->tgt1C = (short)(((int)fn_40d010(shift) * obj->f174 >> 14)
                                + (-owner->field208 >> 8));
            obj->tgt1A = (short)((-owner->field204 >> 4) - obj->f176);
            shift = (shift >> 4) - 0x400;
            obj->val10 = 0;
            shift &= 0xfff;
            obj->val12 = (short)shift;
            obj->val14 = 0;
            if (*(short *)entry & 0x100) {
                obj->val8 = 0;
                obj->valC = 0;
                obj->valA = (short)shift;
                obj->cur0 = obj->tgt18;
                obj->cur1 = obj->tgt1A;
                obj->cur2 = obj->tgt1C;
            }
        } else {
            obj->tgt1A = obj->f164;
            obj->tgt18 = obj->f160;
            obj->tgt1C = (short)-obj->f162;
            obj->val14 = obj->f16c;
            t18 = obj->tgt18;
            t1a = obj->tgt1A;
            t1c = obj->tgt1C;
            if (*entry & 0x02) {
                dx = (int)owner->field29c - (int)t18;
                dy = (int)owner->field29e + (int)t1c;
                obj->val12 = (short)fn_41ae90(dx, dy);
                if ((*(short *)entry & 0x400)
                    || fn_40cb00(owner, (owner->field304 == 0
                                         || owner->field304 == 0x1b
                                         || owner->field304 == 0x1c
                                         || owner->field304 == 0x1d))) {
                    if (obj->flags154 & 0x80)
                        goto skip;
                }
                {
                    int a = (owner->field204 >> 4) + obj->tgt1A;
                    int angle = fn_41ae40(dx * dx + dy * dy);
                    obj->val10 = (short)fn_41ae90(a, angle);
                }
            skip:
                ;
            } else {
                obj->val10 = obj->f16a;
                obj->val12 = obj->f168;
            }
        }
    }

    if (g_00a371dc == 0x82) {
        g_00a371dc = g_00a371de;
        obj->field130 = 5;
        obj->shift134 = 2;
        obj->flags154 &= 0x8fff;
        return;
    }

    if ((g_00a371dc == 0x81 && (*entry & 0x80) == 0)
        || (obj->flags154 & 0x80) == 0) {
        obj->val8 = obj->val10;
        obj->valA = obj->val12;
        obj->valC = obj->val14;
        obj->cur0 = obj->tgt18;
        obj->cur1 = obj->tgt1A;
        obj->cur2 = obj->tgt1C;
    }

    if (g_00a371dc != 0x80 && g_00a371dc != 0x82)
        return;

    t18 = obj->tgt18;
    if (abs(t18 - obj->cur0) > 0x20)
        return;
    t1a = obj->tgt1A;
    if (abs(t1a - obj->cur1) > 0x20)
        return;
    t1c = obj->tgt1C;
    if (abs(t1c - obj->cur2) > 0x08)
        return;

    obj->val8 = obj->val10;
    obj->valA = obj->val12;
    obj->valC = obj->val14;
    obj->cur0 = t18;
    obj->cur1 = t1a;
    obj->cur2 = t1c;

    if (g_00a371dc == 0x80) {
        g_00a371dc = 0x81;
        obj->field130 = 5;
        obj->shift134 = 2;
        return;
    }

    g_00a371dc = g_00a371de;
    obj->field130 = 5;
    obj->shift134 = 2;
    obj->flags154 &= 0x8fff;
}
