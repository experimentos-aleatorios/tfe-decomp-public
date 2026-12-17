/*
 * src/g16/t_432d70.c -- Clean C reconstruction of 0x00432d70 (1746 B code / 1760 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00432d70..0x00433450 (TU 16 / g16, GAME — closes 100% of TU 16).
 * - Semantics: Aiming/turn-rate helper. Validates self/target flags and geometry,
 *   computes heading delta toward target (atan2 via fn_41ae90 or sector-table path),
 *   checks arc sectors in g_00a69370, calls fn_454000/fn_453280/fn_430720/fn_441530,
 *   updates globals g_00a2d880..g_00a2d898, and adjusts self->field20->w44.
 * - Calling convention: __fastcall (ecx=self, edx=target).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 1760/1760 B (1746 B code), differing=0, 41 relocs,
 *   0 /W3 /WX warnings, lawcheck --strict-code CLEAN, PLANT OK.
 */
#include <stdlib.h>

typedef struct Obj20 {
    unsigned char pad0[4];
    struct Obj20 *field4;   /* +0x04 */
    unsigned char pad8[0x40 - 0x08];
    short w40;              /* +0x40 */
    short pad42;
    short w44;              /* +0x44 */
} Obj20;

typedef struct Entity {
    unsigned char pad0[0x20];
    Obj20 *field20;         /* +0x20 */
    unsigned char pad24[0x200 - 0x24];
    int x200;               /* +0x200 */
    int y204;               /* +0x204 */
    int z208;               /* +0x208 */
    unsigned char pad20c[0x248 - 0x20c];
    unsigned int flags248;  /* +0x248 */
    unsigned int flags24c;  /* +0x24c */
    unsigned int flags250;  /* +0x250 */
    unsigned char pad254[0x294 - 0x254];
    unsigned int flags294;  /* +0x294 */
    unsigned char pad298[0x2b6 - 0x298];
    short w2b6;             /* +0x2b6 */
    unsigned char pad2b8[0x2c2 - 0x2b8];
    short w2c2;             /* +0x2c2 */
    short w2c4;             /* +0x2c4 */
    unsigned char pad2c6[0x2e8 - 0x2c6];
    unsigned short w2e8;    /* +0x2e8 */
    unsigned char pad2ea[0x2f2 - 0x2ea];
    unsigned char b2f2;     /* +0x2f2 */
    unsigned char pad2f3[0x305 - 0x2f3];
    unsigned char b305;     /* +0x305 */
} Entity;

typedef struct ArcEntry {
    short lo;               /* +0 */
    short hi;               /* +2 */
    unsigned char pad4[6];  /* 10 bytes */
} ArcEntry;

typedef struct Vector {
    int vx;
    int vy;
    int vz;
    int pad;
} Vector;

extern int g_00a2d880;
extern int g_00a2d884;
extern int g_00a2d888;
extern int g_00a2d890;
extern int g_00a2d894;
extern int g_00a2d898;
extern ArcEntry g_00a69370[];

extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_42f7e0(Entity *obj);
extern unsigned char __fastcall fn_430720(Entity *obj);
extern int __fastcall fn_441530(int count);
extern short __fastcall fn_453280(short first, int count, short last);
extern int __fastcall fn_454000(Vector *v1, Vector *v2, int dist, Entity *self, int p293c, int zero, int two);

void __fastcall t_432d70(Entity *self, Entity *target)
{
    Obj20 *f20;
    short v14;
    int v18;
    int v1c;
    int v20;
    int v24;
    int v28;
    Vector v;
    int dx;
    int dy;
    int eaxv;
    int edxv;
    int dist;
    short siw;
    short bpv2;
    short si4;

    v20 = 0;
    if (target == 0)
        return;

    if ((self->flags248 & 1) == 0) {
        if (self->flags294 & 0x20000000)
            return;
    }

    f20 = self->field20;
    if (f20 == 0)
        return;
    if (target->field20 == 0)
        return;
    if (self->flags248 & 0x12000000)
        return;
    if (self->w2c2 <= 0)
        return;
    if (target->flags248 & 0x12000000)
        return;
    if (target->w2c2 <= 0)
        return;

    dx = (target->x200 - self->x200) >> 8;
    dy = target->z208 - self->z208;
    v18 = (int)f20->w44;
    dy = dy >> 8;
    v28 = dx;
    v24 = dy;

    if ((self->flags248 & 1) == 0) {
        if (self->flags250 & 0x40000) {
            eaxv = fn_41ae90(dx, dy);
            eaxv = eaxv << 4;
            eaxv = eaxv - v18;
            eaxv = eaxv & 0xFFFF;
            if (eaxv <= -0x8000)
                eaxv += 0x10000;
            else if (eaxv >= 0x7FFF)
                eaxv -= 0x10000;
            eaxv /= 16;
            if (eaxv != 0)
                f20->w44 += (short)eaxv;
            if (self->field20 != 0) {
                Obj20 *f4 = self->field20->field4;
                if (f4 != 0)
                    f4->w40 = 0;
            }
            return;
        }
    }

    if (self->flags294 & 0x08000000) {
        v20 = fn_42f7e0(self);
        if (v20 != 0) {
            if (v20 & 2) {
                v18 = (v18 + 0x2000) & 0xFFFF;
            } else {
                v18 = (v18 + 0xFFFFE000) & 0xFFFF;
            }
        }
    }

    bpv2 = 1;
    if ((self->flags248 & 1) == 0 && (self->flags294 & 0x08000000) == 0) {
        int esi_adj;
        int ang;

        esi_adj = v18 - 0x8000;
        ang = v18;
        switch (self->b305) {
        case 2:
        case 6:
            v1c = ang + 0x4000;
            break;
        case 3:
        case 7:
            ang -= 0x4000;
            /* fallthrough */
        case 4:
            v1c = ang;
            break;
        case 5:
        default:
            v1c = esi_adj;
            break;
        }

        dist = fn_41ae40(v28 * v28 + v24 * v24);
        dist -= dist >> 3;
        if (dist > (int)self->w2c4 + 0x32)
            dist = (int)self->w2c4 + 0x32;
        if (dist < 0x64)
            dist = 0x64;

        v.vx = (-self->x200) >> 8;
        v.vz = self->z208 >> 8;
        edxv = (self->flags248 & 0x4000) ? 0x80 : 0x30;
        v.vy = -1 - edxv - (int)self->w2b6;

        v14 = (short)fn_454000(&v, &v, dist, self, 0x293c, 0, 2);
        self->flags24c &= 0xFFFFFE3F;
        self->w2e8 &= 0xEFFF;
        esi_adj += 0x4000;
        siw = (short)esi_adj;

        /* arc check 1 */
        {
            short bp = 0;
            short bx = 1;
            for (; bp < (short)v14; bp++) {
                if (siw >= g_00a69370[bp].lo && siw <= g_00a69370[bp].hi ||
                    g_00a69370[bp].lo > g_00a69370[bp].hi &&
                    (siw >= g_00a69370[bp].lo || siw <= g_00a69370[bp].hi)) {
                    bx = 0;
                    break;
                }
            }
            if (bx == 0)
                self->flags24c |= 0x80;
        }

        esi_adj += 0x4000;
        siw = (short)esi_adj;
        /* arc check 2 */
        {
            short bp = 0;
            short bx = 1;
            for (; bp < (short)v14; bp++) {
                if (siw >= g_00a69370[bp].lo && siw <= g_00a69370[bp].hi ||
                    g_00a69370[bp].lo > g_00a69370[bp].hi &&
                    (siw >= g_00a69370[bp].lo || siw <= g_00a69370[bp].hi)) {
                    bx = 0;
                    break;
                }
            }
            if (bx == 0)
                self->flags24c |= 0x100;
        }

        esi_adj += 0x4000;
        siw = (short)esi_adj;
        /* arc check 3 */
        {
            short bp = 0;
            short bx = 1;
            for (; bp < (short)v14; bp++) {
                if (siw >= g_00a69370[bp].lo && siw <= g_00a69370[bp].hi ||
                    g_00a69370[bp].lo > g_00a69370[bp].hi &&
                    (siw >= g_00a69370[bp].lo || siw <= g_00a69370[bp].hi)) {
                    bx = 0;
                    break;
                }
            }
            if (bx == 0)
                self->flags24c |= 0x40;
        }

        /* arc check 4 against v1c */
        {
            short siv = 0;
            short ang1c = (short)v1c;
            bpv2 = 1;
            for (; siv < (short)v14; siv++) {
                if (ang1c >= g_00a69370[siv].lo && ang1c <= g_00a69370[siv].hi ||
                    g_00a69370[siv].lo > g_00a69370[siv].hi &&
                    (ang1c >= g_00a69370[siv].lo || ang1c <= g_00a69370[siv].hi)) {
                    bpv2 = 0;
                    break;
                }
            }
            if (bpv2 == 0) {
                self->w2e8 |= 0x1000;
                si4 = (short)(fn_453280((short)v1c, (short)v14, 1) - v1c);
            }
        }

        if (fn_430720(self)) {
            if (self->w2e8 & 0x1000) {
                self->b305 = 0;
                eaxv = fn_41ae90(v28, v24);
                eaxv = eaxv << 4;
                eaxv = eaxv - v18;
                eaxv = eaxv & 0xFFFF;
                if (eaxv <= -0x8000)
                    eaxv += 0x10000;
                else if (eaxv >= 0x7FFF)
                    eaxv -= 0x10000;
                eaxv /= 16;
                if (eaxv != 0)
                    f20->w44 += (short)eaxv;
                if (self->field20 != 0) {
                    Obj20 *f4 = self->field20->field4;
                    if (f4 != 0)
                        f4->w40 = 0;
                }
                return;
            }
        }
    }

    if (bpv2 == 0) {
        if (si4 > 0) {
            int a = (si4 > 0x320) ? 0x320 : si4;
            f20->w44 += (short)a;
            return;
        } else {
            int a = -(int)si4;
            if (a > 0x320)
                a = 0x320;
            f20->w44 -= (short)a;
            return;
        }
    } else {
        int dlt = fn_41ae90(v28, v24) << 4;
        dlt = (dlt - v18) & 0xFFFF;
        if (dlt <= -0x8000)
            dlt += 0x10000;
        else if (dlt >= 0x7FFF)
            dlt -= 0x10000;

        if (self->flags248 & 1) {
            if (abs(dlt) >= 0x4000)
                return;
            g_00a2d880 = -(self->x200 >> 8);
            g_00a2d884 = self->y204 >> 4;
            g_00a2d888 = self->z208 >> 8;
            g_00a2d890 = -(target->x200 >> 8);
            g_00a2d894 = target->y204 >> 4;
            g_00a2d898 = target->z208 >> 8;
            if (fn_441530(4) != 0)
                return;
            if (v20 != 0) {
                f20->w44 += (short)(dlt / 4);
                return;
            } else {
                f20->w44 += (short)(dlt / 3);
                return;
            }
        } else {
            int divv;
            int q;

            switch (self->b2f2) {
            case 17:
                divv = (v20 != 0) ? 16 : 12;
                break;
            case 20:
            case 21:
            case 22:
                divv = (v20 != 0) ? 16 : 12;
                break;
            case 5:
            case 6:
                divv = (v20 != 0) ? 4 : 3;
                break;
            case 14:
                divv = (v20 != 0) ? 4 : 3;
                break;
            default:
                divv = (v20 != 0) ? 8 : 6;
                break;
            }

            if (dlt < 0) {
                if (self->flags24c & 0x40)
                    return;
                q = dlt / divv;
                if (q < -0x300) {
                    f20->w44 += (short)-0x300;
                    return;
                }
                f20->w44 += (short)q;
                return;
            } else {
                if (self->flags24c & 0x80)
                    return;
                q = dlt / divv;
                if (q < 0x300) {
                    f20->w44 += (short)0x300;
                    return;
                }
                f20->w44 += (short)q;
                return;
            }
        }
    }
}
