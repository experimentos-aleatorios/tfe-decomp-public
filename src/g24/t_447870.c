/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00447870..0x00447e9a (1584 B span, TU 24, GAME).
 * - Signature: void t_447870(void); no args, plain ret, FPO frame sub esp,0x18.
 * - Semantics: per-tick refresh of the 432 actor slots in g_00a312e4[]:
 *   flag maintenance, animation-id bookkeeping, draw-state selection and
 *   the final 60 Hz / 12 Hz timer advance.
 * - MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */

typedef struct AnimInfo {
    unsigned int field0;                 /* +0x00 */
    union {
        unsigned int word4;              /* +0x04 (dword view) */
        struct {
            unsigned char pad[3];
            unsigned char flags;         /* +0x07 (byte view) */
        } bytes;
    } field4;
    unsigned char pad8[0x1c];
} AnimInfo;

typedef struct ObjInfo {
    unsigned char pad0[8];
    void *field_08;                      /* +0x08 */
    unsigned char field_0c;              /* +0x0c */
    unsigned char pad0d[2];
    unsigned char field_0f;              /* +0x0f */
    unsigned char field_10;              /* +0x10 */
    unsigned char field_11;              /* +0x11 */
    unsigned char field_12;              /* +0x12 */
    unsigned char field_13;              /* +0x13 */
    unsigned char pad14[2];
    unsigned char field_16;              /* +0x16 */
    unsigned char field_17;              /* +0x17 */
    unsigned char field_18;              /* +0x18 */
    unsigned char field_19;              /* +0x19 */
    unsigned char field_1a;              /* +0x1a */
    unsigned char pad1b[0xd];
    unsigned short field_28;             /* +0x28 */
} ObjInfo;

typedef struct SubObj {
    unsigned char pad0[0x10];
    short field_10;                      /* +0x10 */
    short field_12;                      /* +0x12 */
    short field_14;                      /* +0x14 */
    unsigned char pad16[0x2a];
    short field_40;                      /* +0x40 */
    short field_42;                      /* +0x42 */
    short field_44;                      /* +0x44 */
} SubObj;

typedef struct Obj {
    ObjInfo *info;                       /* +0x00 */
    SubObj *sub;                         /* +0x04 */
    void *field_08;                      /* +0x08 */
    short field_0c;                      /* +0x0c */
    short field_0e;                      /* +0x0e */
    short field_10;                      /* +0x10 */
    unsigned char pad12[2];
    short field_14;                      /* +0x14 */
    short field_16;                      /* +0x16 */
    short field_18;                      /* +0x18 */
    unsigned char pad1a[6];
    unsigned int field_20;               /* +0x20 */
    unsigned int field_24;               /* +0x24 */
    unsigned int field_28;               /* +0x28 */
    unsigned char field_2c;              /* +0x2c */
    unsigned char field_2d;              /* +0x2d */
    unsigned char field_2e;              /* +0x2e */
    unsigned char field_2f;              /* +0x2f */
    unsigned char field_30;              /* +0x30 */
    unsigned char pad31[1];
    unsigned short field_32[0x100];      /* +0x32 */
} Obj;

typedef struct Obj448520 {
    unsigned char pad0[0x28];
    unsigned int flags;                  /* +0x28 */
} Obj448520;

typedef struct G6560 {
    unsigned char pad0[0x14];
    void *field_14;                      /* +0x14 */
    unsigned char pad18[0x230];
    unsigned int field_248;              /* +0x248 */
    unsigned char pad24c[0x70];
    short field_2bc;                     /* +0x2bc */
} G6560;

typedef struct Obj8 {
    unsigned char pad0[4];
    void *field_4;                       /* +0x04 */
} Obj8;

typedef struct Obj8_4 {
    unsigned char pad0[8];
    unsigned int field_8;                /* +0x08 */
} Obj8_4;

typedef struct Ctx Ctx;
typedef struct Edx4 Edx4;
typedef struct Node Node;

extern unsigned short *g_004b5c58;
extern int g_004c654c;
extern int g_004c6550;
extern int g_004c6554;
extern short g_004c6558;
extern G6560 *g_004c6560;
extern int g_00a2d7ec;
extern int g_00a2d814;
extern AnimInfo *g_00a2fa00;
extern int g_00a2f0c0;
extern int g_00a2f0c4;
extern Obj *g_00a312e4[];
extern short g_00a365ee;
extern short g_00a5c660;
extern short g_00a5c664;
extern char g_00a5c680[];
extern int g_00a5c760;
extern int g_00a5c768;
extern unsigned char g_00a5c7b4;
extern int g_00a6900c;

extern void __fastcall fn_4126d0(int val, int unused_edx, int a1, int a2, short a3);
extern void __fastcall fn_415290(Obj *obj, int mode);
extern void __fastcall fn_415f50(Obj *self);
extern void __fastcall fn_418c10(void);
extern int  __fastcall fn_4357a0(Obj *obj);
extern void __fastcall fn_447450(Obj *obj, void *edx, void *arg, int a, int b);
extern int  __fastcall fn_447ea0(Ctx *ctx, Edx4 *edx, unsigned int *colorPtr, int dir);
extern void __fastcall fn_447f10(Obj *self);
extern void __fastcall fn_4480c0(Obj *obj, int index);
extern void __fastcall fn_448520(Obj448520 *obj, int index, int flag);
extern void __fastcall fn_448590(Node *node);
extern void __fastcall fn_4485e0(Obj *obj);
extern void __fastcall fn_44e710(Ctx *ctx, void *arg);
extern void __fastcall fn_44e840(Node *node, void *transform);

void t_447870(void)
{
    int bShow;          /* [esp+0x10] */
    int now;            /* [esp+0x14] */
    int i;              /* [esp+0x18] */
    int flags24;        /* [esp+0x1c] */
    G6560 *ctx;         /* [esp+0x20] */
    int skipFlag;       /* [esp+0x24] */

    ctx = g_004c6560;
    /* snapshot the tick counters */
    now = g_004c6554;
    for (i = 0; i < 0x1b0; i++) {
        Obj *obj = g_00a312e4[i];

        if (obj != 0) {
            if (obj->field_2c & 0x40)
                fn_418c10();

            obj->field_24 &= ~4u;
            skipFlag = 0;
            if ((obj->field_28 & 0x80000000u) != 0 && g_004c6560->field_14 != obj) {
                if (g_004b5c58[fn_4357a0(obj) + 0xc] == 0) {
                    if (g_004c6558 == 8 && g_00a6900c != 0 && fn_4357a0(obj) == 0x14)
                        obj->field_2c &= 0xFE;
                    else
                        obj->field_2c |= 1;
                } else {
                    obj->field_2c &= 0xFE;
                }
            }

            if (obj->field_2c & 1) {
                int bAlive;

                flags24 = obj->field_24;

                if (obj->field_2c & 4) {
                    if (obj->field_28 & (1 << 16)) {
                        if (obj->info->field_1a != 0) {
                            if (obj->info->field_19 > obj->info->field_1a) {
                                fn_415290(obj, 5);
                            } else {
                                if ((g_00a5c7b4 & 0x50) == 0)
                                    fn_4126d0((unsigned char)obj->info->field_1a -
                                              (unsigned char)obj->info->field_19,
                                              0x10a, 0x10, 0xc, g_00a365ee);
                                obj->info->field_19 += (unsigned char)((now - g_004c6550) / 60);
                            }
                        }
                    }

                    if (flags24 & 0x8000000u) {
                        if (obj->info->field_16 == 0) {
                            obj->field_24 &= 0xF7FFFFFFu;
                        } else if (obj->info->field_18 > obj->info->field_16) {
                            if (obj->field_24 & 0x80u) {
                                fn_415f50(obj);
                                obj->field_2c &= 0xFB;
                                obj->field_24 &= ~0x80u;
                            }
                            obj->field_24 &= 0xF7FFFFFFu;
                            fn_415290(obj, 5);
                        } else {
                            obj->info->field_18 += (unsigned char)((now - g_004c654c) / 6);
                        }
                    }
                }

                if (((obj->field_2c & 4) == 0 || (obj->field_28 & 0x30000u) != 0) &&
                    (obj->field_28 & 0x2000u) != 0) {
                    short anim28 = obj->info->field_28;
                    if (ctx->field_2bc == (short)(anim28 & 0xDFFFu)) {
                        if (anim28 & 0x2000u) {
                            if ((ctx->field_248 & (1 << 16)) != 0 && (obj->field_2c & 0x20) == 0) {
                                obj->field_2c |= 0x20;
                                fn_415290(obj, 5);
                            }
                        } else {
                            if ((ctx->field_248 & (1 << 16)) == 0 && (obj->field_2c & 0x20) == 0) {
                                obj->field_2c |= 0x20;
                                fn_415290(obj, 5);
                            }
                        }
                    }
                }

                if ((obj->field_2c & 8) && (flags24 & 0x10000000u)) {
                    if (obj->info->field_17 == 0) {
                        obj->field_24 &= 0xEFFFFFFFu;
                    } else if (obj->info->field_18 > obj->info->field_17) {
                        if (obj->field_24 & 0x100u) {
                            fn_415f50(obj);
                            obj->field_2c &= 0xF7;
                            obj->field_24 &= 0xFFFFFEFFu;
                        }
                        obj->field_24 &= 0xEFFFFFFFu;
                        fn_415290(obj, 5);
                    } else {
                        obj->info->field_18 += (unsigned char)((now - g_004c654c) / 6);
                    }
                }

                if (obj->field_24 & 0x40u)
                    fn_448590((Node *)obj);

                obj->sub->field_40 = obj->field_14;
                obj->sub->field_42 = obj->field_16;
                obj->sub->field_44 = obj->field_18;
                bShow = 0;

                {
                    int val;

                    bAlive = 0;
                    if ((obj->field_28 & 0x1F0u) == 0x1F0u)
                        skipFlag = 1;

                    if ((unsigned char)obj->field_2e < g_00a2f0c0 - 5 ||
                        (unsigned char)obj->field_2e > g_00a2f0c0 + 5 ||
                        (unsigned char)obj->field_2f < g_00a2f0c4 - 5 ||
                        (unsigned char)obj->field_2f > g_00a2f0c4 + 5) {
                        bAlive = 1;
                        bShow = 1;
                    } else if (obj->field_2d > 1) {
                        int j;

                        for (j = 0; j < (unsigned char)obj->field_2d; j++) {
                            if (g_00a2fa00[obj->field_32[j]].field4.bytes.flags & 0x20)
                                break;
                        }
                        if (j == (unsigned char)obj->field_2d) {
                            bAlive = 1;
                            bShow = 1;
                        }
                    } else if (skipFlag == 0) {
                        if (obj->field_2d != 0 &&
                            (g_00a2fa00[obj->field_32[0]].field4.word4 & 0x20000000u) == 0) {
                            bAlive = 1;
                            bShow = 1;
                        } else {
                            val = ((int)g_00a5c660 - obj->field_0c) * g_00a5c760;
                            val -= ((int)obj->field_10 + g_00a5c664) * g_00a5c768;
                            if (val > 0x160000) {
                                bAlive = 1;
                                bShow = 1;
                            } else {
                                if (val < 0)
                                    bShow = 1;
                                if (val < -0x160000)
                                    bAlive = 1;
                            }
                        }
                    }
                }

                if (obj->field_2c & 4) {
                    if ((obj->field_2c & 8) == 0) {
                        if (obj->info->field_0f != 0)
                            fn_448520((Obj448520 *)obj, (unsigned char)obj->info->field_0f, bAlive);
                        if (obj->info->field_12 != 0)
                            fn_4480c0(obj, (unsigned char)obj->info->field_12);
                    } else if ((obj->field_2c & 0x10) == 0) {
                        if (obj->info->field_10 != 0)
                            fn_448520((Obj448520 *)obj, (unsigned char)obj->info->field_10, bAlive);
                        if (obj->info->field_13 != 0)
                            fn_4480c0(obj, (unsigned char)obj->info->field_13);
                    } else {
                        if (obj->info->field_11 != 0)
                            fn_448520((Obj448520 *)obj, (unsigned char)obj->info->field_11, bAlive);
                    }
                    if (!(obj->field_2c & 1))
                        continue;
                } else if (obj->info != 0) {
                    fn_448520((Obj448520 *)obj, (unsigned char)obj->info->field_0c, bAlive);
                    fn_4480c0(obj, (unsigned char)obj->info->field_0c);
                }

                if (bShow == 0) {
                        obj->sub->field_10 = (short)-obj->field_0c;
                        obj->sub->field_12 = obj->field_0e;
                        obj->sub->field_14 = obj->field_10;

                        if ((obj->field_24 & 0x2000000u) || (obj->field_24 & 0x4000000u)) {
                            if (obj->field_24 & 0x2000000u) {
                                if (obj->field_2c & 4) goto do_render; else
                                    goto skip_render;
                            } else if (!(obj->field_2c & 8)) {
                                goto skip_render;
                            }
                        }

                        do_render: if ((flags24 & 2u) != 0 || (flags24 & 0x200u) != 0) {
                            if (!((obj->field_2c & 4) && obj->info->field_12 == 3) &&
                                !((obj->field_2c & 8) && obj->info->field_13 == 3))
                                fn_447f10(obj);
                        }
skip_render:

                        if (obj->field_30 != 0xFF) {
                            obj->field_24 |= 4u;
                            if (obj->field_08 != 0) {
                                fn_44e710((Ctx *)obj, g_00a5c680);
                            } else {
                                if (obj->field_2c & 2) {
                                    int dir;

                                    dir = obj->field_28 & 0x20000000u;
                                    if (fn_447ea0((Ctx *)obj, (Edx4 *)&obj->field_14,
                                                  &obj->field_20, dir) != 0)
                                        obj->field_28 |= 0x20000000u;
                                    else
                                        obj->field_28 &= 0xDFFFFFFFu;
                                }
                                fn_44e840((Node *)obj->sub, g_00a5c680);
                            }

                            if (obj->field_28 & 0x100000u)
                                fn_447450(obj, obj->sub, (void *)(g_00a2d7ec + 0xA0), 5, 2);
                            else
                                fn_447450(obj, obj->sub, (void *)g_00a2d814, 5, 2);

                            if (obj->field_24 & 0x40u) {
                                Obj8 *o8 = (Obj8 *)obj->info->field_08;
                                Obj8_4 *o84 = (Obj8_4 *)o8->field_4;

                                if (o84->field_8 & 0x10000u)
                                    fn_4485e0(obj);
                            }
                        }
                }
            }
        }
    }

    g_004c6550 += ((now - g_004c6550) / 60) * 60;
    g_004c654c += ((now - g_004c654c) / 6) * 6;
}
