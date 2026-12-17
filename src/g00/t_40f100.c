#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <windows.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040f100 (TU 0, GAME).
 * - Semantics: Movement/update tick: speed scale, steering from probe data,
 *   ground/height collision selection, then state-based velocity suppression.
 * - Frame layout (locked from target): saved204, found204, angle then three
 *   16-byte records (trace, probe, probe2) = 0x3c bytes of locals.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
typedef struct TraceResult {
    int x;
    int delta;
    int y;
    int reserved;
} TraceResult;

typedef struct Probe {
    int flags;
    int id;
    short f34;
    short f36;
    int pad;
} Probe;

typedef struct Sub20 {
    unsigned char pad00[0x44];
    unsigned short w44;
} Sub20;

typedef struct Obj40f100 {
    unsigned char pad00[0x20];
    Sub20 *f20;
    unsigned char pad24[0x1e8 - 0x24];
    int f1e8;
    int f1ec;
    unsigned char pad1f0[0x200 - 0x1f0];
    int f200;
    int f204;
    int f208;
    unsigned char pad20c[0x218 - 0x20c];
    short f218;
    short f21a;
    short f21c;
    unsigned char pad21e[0x220 - 0x21e];
    short f220;
    short f222;
    short f224;
    unsigned char pad226[0x248 - 0x226];
    unsigned int f248;
    unsigned int f24c;
    unsigned char pad250[0x270 - 0x250];
    int f270;
    unsigned char pad274[0x294 - 0x274];
    unsigned int f294;
    unsigned char pad298[0x2a0 - 0x298];
    short f2a0;
    unsigned char pad2a2[0x2a6 - 0x2a2];
    short f2a6;
    short f2a8;
    unsigned char pad2aa[0x2ae - 0x2aa];
    short f2ae;
    short f2b0;
    unsigned char pad2b2[0x2e8 - 0x2b2];
    unsigned char f2e8;
    unsigned char pad2e9[0x2ec - 0x2e9];
    unsigned char f2ec;
    unsigned char pad2ed[0x2f1 - 0x2ed];
    unsigned char f2f1;
    unsigned char pad2f2[0x302 - 0x2f2];
    unsigned char f302;
    unsigned char pad303;
    unsigned char f304;
    unsigned char f305;
    unsigned char pad306[0x309 - 0x306];
    unsigned char f309;
    unsigned char pad30a[0x32c - 0x30a];
    int f32c;
    unsigned char pad330[0x334 - 0x330];
    int f334;
} Obj40f100;

extern unsigned int *g_004b5c58;
extern int g_00a2d380;
extern unsigned char g_00a366d6;

extern int __fastcall fn_40a370(Obj40f100 *obj, TraceResult *trace);
extern void __fastcall fn_40c380(Obj40f100 *obj, void *edx, TraceResult *out);
extern void __fastcall fn_40c3f0(Obj40f100 *obj, TraceResult *trace);
extern short __fastcall fn_40cff0(int theta);
extern short __fastcall fn_40d010(int theta);
extern void __fastcall fn_40ef80(Obj40f100 *obj, int delta);
extern void __fastcall fn_40f050(Obj40f100 *obj, int delta);
extern int __fastcall fn_41cb60(Obj40f100 *obj, int h1, int h2, int a1,
                                int a2, int a3, int a4, int a5, int a6,
                                int a7, int a8, int *out, int a9);
extern int __fastcall fn_42f7e0(const Obj40f100 *obj);
extern int __fastcall fn_4412f0(Obj40f100 *obj, int h1, int h2, Probe *out);
extern void *__fastcall fn_445950(unsigned short key);
extern int __fastcall fn_448a30(int mode);

int __fastcall t_40f100(Obj40f100 *obj)
{
    TraceResult trace;
    Probe probe;
    TraceResult probe2;
    int saved204;
    int found204;
    int angle;
    int scale;

    obj->f21c = 0;
    obj->f21a = 0;
    obj->f218 = 0;

    if (obj->f248 & 1) {
        unsigned int fl = obj->f248;
        if (!(obj->f294 & 0x1000) && !(fl & 0x20)) {
            unsigned char st;
            st = obj->f305;
            if (st != 0x0c && st != 0x0d && st != 0x0e) {
                if (st == 1) {
                    if (g_00a366d6 >= 0x0c)
                        g_00a366d6 = 0x0c;
                    else
                        g_00a366d6++;
                } else {
                    g_00a366d6 = 2;
                }
            }
        }
        {
            int spd;
            if (!(*(unsigned char *)g_004b5c58 & 8))
                spd = g_00a2d380;
            else
                spd = 2;
            scale = spd * g_00a366d6;
        }
    }

    if (obj->f2ec != 0)
        return;
    if (obj->f1e8 == 0)
        return 0;

    fn_40c380(obj, (void *)obj->f1e8, &trace);
    fn_40c3f0(obj, &trace);
    if (obj->f2f1 == 0)
        trace.delta = fn_40a370(obj, &trace);
    angle = obj->f20->w44;

    if (obj->f1e8 == obj->f1ec) {
        if ((obj->f248 & 1) &&
            (obj->f305 == 1 || obj->f305 == 5 || obj->f304 == 0x15)) {
            if (obj->f305 == 5 || obj->f304 == 0x15) {
                obj->f220 = obj->f218 = (short)((fn_40d010(angle) * 5) >> 6);
                obj->f224 = obj->f21c = (short)((-(fn_40cff0(angle) * 5)) >> 6);
            }
        } else if (obj->f2a0 == 0 && !(obj->f248 & 0x2000)) {
            obj->f218 = (short)(((short)trace.x - obj->f220) << 8);
            obj->f21c = (short)(((short)trace.y - obj->f224) << 8);
            if (obj->f305 == 6 || obj->f305 == 7) {
                int dot;
                dot = (int)(short)fn_40cff0(angle) * (short)obj->f218 +
                      (int)(short)fn_40d010(angle) * (short)obj->f21c;
                dot >>= 14;
                if (dot != 0) {
                    if ((obj->f305 == 6 && dot < 0) ||
                        (obj->f305 == 7 && dot > 0)) {
                        obj->f218 = 0;
                        obj->f21c = 0;
                    }
                }
            }
        }
    }

    if (obj->f2a0 != 0 && fn_42f7e0(obj) != 0)
        goto L34c;
    obj->f24c &= ~0x200u;

L34c:
    if ((obj->f248 & 1) && obj->f305 == 1) {
        obj->f220 = obj->f218 = (short)((fn_40d010(angle) * scale) >> 6);
        obj->f224 = obj->f21c = (short)((-(fn_40cff0(angle) * scale)) >> 6);
        if (obj->f2a0 == 0)
            fn_40ef80(obj, trace.delta);
        fn_40f050(obj, trace.delta);
        goto L6f6;
    }

    if (obj->f2a0 == 0 && !(obj->f248 & 0x2000)) {
        if (!(obj->f248 & 0x1000000)) {
            if (obj->f2f1 != 0) {
                fn_40c380(obj, (void *)obj->f1e8, &probe2);
                obj->f204 = -(((int)(short)obj->f2a8 << 4) + probe2.delta);
            } else {
                fn_40ef80(obj, trace.delta);
            }
        }
        obj->f220 = (short)trace.x;
        obj->f224 = (short)trace.y;
        goto L6f6;
    }

    obj->f220 = (short)trace.x;
    obj->f224 = (short)trace.y;
    trace.x = ((int)(short)obj->f2b0 * fn_40cff0(angle) +
               (int)(short)obj->f2ae * fn_40d010(angle)) >> 6;
    trace.y = ((int)(short)obj->f2b0 * fn_40d010(angle) -
               (int)(short)obj->f2ae * fn_40cff0(angle)) >> 6;
    fn_40c3f0(obj, &trace);
    obj->f218 = (short)trace.x;
    obj->f21c = (short)trace.y;
    if (obj->f248 & 0x2000) {
        fn_40ef80(obj, trace.delta);
        goto L6f6;
    }

    saved204 = obj->f204;
    obj->f21a = (short)((obj->f2a8 - obj->f2a6) << 4);
    obj->f204 = obj->f204 - obj->f21a + obj->f222;

    if (obj->f248 & 0x20) {
        if (fn_4412f0(obj, obj->f200 >> 8, obj->f208 >> 8, &probe) != 0) {
            if (probe.flags & 0x4000) {
                if (abs(obj->f204 >> 4) > (int)probe.f34 &&
                    abs((obj->f204 + trace.delta) >> 4) <= (int)probe.f34) {
                    if (fn_445950((unsigned short)probe.id) == 0) {
                        obj->f21a = (short)((probe.f34 << 4) + saved204 + trace.delta);
                        if (fn_448a30(1) == 0) {
                            obj->f21c = 0;
                            obj->f218 = 0;
                        }
                        goto L6cd;
                    }
                }
            }
            if (probe.flags & 0x1000) {
                if (abs(obj->f204 >> 4) > (int)probe.f36 &&
                    abs((obj->f204 + trace.delta) >> 4) <= (int)probe.f36) {
                    obj->f21a = (short)((probe.f36 << 4) + saved204 + trace.delta);
                    if (fn_448a30(1) == 0) {
                        obj->f21c = 0;
                        obj->f218 = 0;
                    }
                    goto L6cd;
                }
            }
            if (fn_41cb60(obj, obj->f200 >> 8, obj->f208 >> 8, 0, 0, 0, 0,
                          (int)(short)obj->f2a8 - (trace.delta >> 4),
                          abs(obj->f204 >> 4), 0, 0, &found204, 0) != 0) {
                obj->f21a = (short)((found204 << 4) + saved204 + trace.delta);
                if (fn_448a30(1) == 0) {
                    obj->f21c = 0;
                    obj->f218 = 0;
                }
                goto L6cd;
            }
        }
    }
    obj->f21a -= obj->f222;

L6cd:
    obj->f222 += obj->f21a;
    obj->f204 = saved204;
    fn_40f050(obj, trace.delta);

L6f6:
    obj->f1ec = obj->f1e8;
    if (obj->f248 & 0x20)
        return 0;

    if (obj->f305 == 2 || obj->f305 == 3) {
        obj->f218 = (short)((abs(fn_40cff0(angle)) * (int)(short)obj->f218) >> 14);
        obj->f21c = (short)((abs(fn_40d010(angle)) * (int)(short)obj->f21c) >> 14);
    }

    if (obj->f2f1 & 2) {
        obj->f21c = 0;
        obj->f218 = 0;
    }
    if (obj->f302 != 0 && obj->f305 == 0 && obj->f304 == 5) {
        obj->f21c = 0;
        obj->f218 = 0;
    }
    if (obj->f302 != 0 && obj->f305 == 0x14 &&
        (obj->f304 == 0x20 || obj->f304 == 0x21)) {
        obj->f21c = 0;
        obj->f218 = 0;
    }
    if (obj->f309 == 0x51) {
        obj->f21c = 0;
        obj->f218 = 0;
    }
    if (obj->f305 == 0x14 && obj->f309 != 0x55 &&
        obj->f334 - obj->f32c <= 500) {
        obj->f21c = 0;
        obj->f218 = 0;
    }
    if ((obj->f294 & 0x400000) && obj->f334 - obj->f32c <= obj->f270) {
        obj->f21c = 0;
        obj->f218 = 0;
    }
    if (obj->f305 == 0x1b || obj->f305 == 0x1c || obj->f305 == 0x1d ||
        obj->f305 == 9 || (obj->f2e8 & 0x80) != 0) {
        obj->f21c = 0;
        obj->f218 = 0;
    }
    if (obj->f248 & 1) {
        if (obj->f305 == 0x0c && (obj->f2a0 == 0 || fn_448a30(1) == 0)) {
            obj->f21c = 0;
            obj->f218 = 0;
        }
        if (obj->f304 == 0 && obj->f2f1 == 0) {
            obj->f21c = 0;
            obj->f218 = 0;
        }
        if (obj->f305 == 0 && obj->f302 != 0) {
            obj->f21c = 0;
            obj->f218 = 0;
        }
        if ((obj->f294 & 0x400000) && (obj->f302 == 1 || obj->f302 == 2)) {
            obj->f21c = 0;
            obj->f218 = 0;
        }
    } else {
        if (obj->f304 == 0 || obj->f302 != 0) {
            obj->f21c = 0;
            obj->f218 = 0;
        }
    }
    if (obj->f24c & 0x20000) {
        obj->f21c = 0;
        obj->f218 = 0;
    }
    return 0;
}
