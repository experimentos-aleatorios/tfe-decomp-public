/*
 * src/g12/t_424b60.c -- Clean C reconstruction of 0x00424b60..0x00425720 (TU 12, GAME)
 *
 * PORT NOTES:
 * - Two contiguous routines from TU 12 packed in one 3,008-byte span:
 *   1) t_424b60 (0x00424b60..0x004250b0, 1,352 B code / 1,360 B span):
 *      Object factory/dispatcher. Calls fn_424ad0(obj, type) to obtain a new or
 *      looked-up sub-object esi; if non-null, dispatches via a 47-slot jump table
 *      on type (1..47, excluding 34/35/38/40) to the initializer helper.
 *   2) t_4250b0 (0x004250b0..0x00425720, 1,644 B code / 1,648 B span; 2 census rows
 *      0x004250b0 + 0x00425280):
 *      Scaled mesh quad/triangle renderer. Scales MeshData vertices by (sx, sy, sz)>>8,
 *      projects quads (fn_458de0 -> g_00a2d7cc) and triangles (fn_458c60 -> g_00a2d7d0),
 *      applies depth-band CLUT/RGB shading, and inserts primitives into the OT via fn_454d20.
 * - Multi-function TU requirement (MSVC 5.0 SP3 C2.EXE 11.00.7022):
 *   Compiling t_4250b0 immediately after the preceding TU-12 FPO function t_424b60
 *   preserves ds:0x491068 == 1 (fpo_locals_use_esp) across Pass 36 tail-duplication
 *   (0x42f060), pricing the [esp+disp] SIB byte (+1 B: 20 B -> 21 B > 20 B) on both
 *   quad and tri shade-clut tails so Pass 36 skips tail-duplication identically to PC.EXE.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Obj { int x; } Obj;

extern Obj * __fastcall fn_424ad0(Obj *a, int b);
extern void __fastcall fn_424a50(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4249b0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4248f0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_424380(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4243b0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4243d0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4243e0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_422dc0(Obj *a, Obj *b, int c);
extern void __fastcall fn_422ef0(Obj *a, Obj *b, int c);
extern void __fastcall fn_4244b0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_424060(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423870(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4238d0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423900(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4234c0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423a70(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423bc0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423c20(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4239c0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4239f0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423ca0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423820(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_422f80(Obj *a, Obj *b, int c);
extern void __fastcall fn_422ff0(Obj *a, Obj *b, int c);
extern void __fastcall fn_423040(Obj *a, Obj *b, int c);
extern void __fastcall fn_4230e0(Obj *a, Obj *b, int c);
extern void __fastcall fn_423140(Obj *a, Obj *b, int c);
extern void __fastcall fn_4231a0(Obj *a, Obj *b, int c);
extern void __fastcall fn_4235f0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423560(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423230(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423fb0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423e40(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_424030(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4244f0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_424590(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_4232b0(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423390(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_423430(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_424620(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_424660(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_424780(Obj *a, Obj *b, int c, int d);
extern void __fastcall fn_424860(Obj *a, Obj *b, int c, int d);

Obj * __fastcall t_424b60(Obj *obj, int type, int a, int b)
{
    Obj *esi = fn_424ad0(obj, type);
    if (esi != 0) {
        switch (type) {
            case 47: fn_424a50(obj, esi, a, b); break;
            case 46: fn_4249b0(obj, esi, a, b); break;
            case 45: fn_4248f0(obj, esi, a, b); break;
            case 27: fn_424380(obj, esi, a, b); break;
            case 28: fn_4243b0(obj, esi, a, b); break;
            case 42: fn_4243d0(obj, esi, a, b); break;
            case 41: fn_4243e0(obj, esi, a, b); break;
            case 26: fn_422dc0(obj, esi, a); break;
            case 1:  fn_422ef0(obj, esi, a); break;
            case 25: fn_4244b0(obj, esi, a, b); break;
            case 24: fn_424060(obj, esi, a, b); break;
            case 19: fn_423870(obj, esi, a, b); break;
            case 20: fn_4238d0(obj, esi, a, b); break;
            case 21: fn_423900(obj, esi, a, b); break;
            case 23: fn_4234c0(obj, esi, a, b); break;
            case 14: fn_423a70(obj, esi, a, b); break;
            case 15: fn_423bc0(obj, esi, a, b); break;
            case 18: fn_423c20(obj, esi, a, b); break;
            case 16: fn_4239c0(obj, esi, a, b); break;
            case 17: fn_4239f0(obj, esi, a, b); break;
            case 12: fn_423ca0(obj, esi, a, b); break;
            case 13: fn_423820(obj, esi, a, b); break;
            case 2:  fn_422f80(obj, esi, a); break;
            case 3:  fn_422ff0(obj, esi, a); break;
            case 4:  fn_423040(obj, esi, a); break;
            case 5:  fn_4230e0(obj, esi, a); break;
            case 37: fn_423140(obj, esi, a); break;
            case 6:  fn_4231a0(obj, esi, a); break;
            case 7:  fn_4235f0(obj, esi, a, b); break;
            case 22: fn_423560(obj, esi, a, b); break;
            case 8:  fn_423230(obj, esi, a, b); break;
            case 9:  fn_423fb0(obj, esi, a, b); break;
            case 11: fn_423e40(obj, esi, a, b); break;
            case 10: fn_424030(obj, esi, a, b); break;
            case 29: fn_4244f0(obj, esi, a, b); break;
            case 30: fn_424590(obj, esi, a, b); break;
            case 31: fn_4232b0(obj, esi, a, b); break;
            case 32: fn_423390(obj, esi, a, b); break;
            case 33: fn_423430(obj, esi, a, b); break;
            case 36: fn_424620(obj, esi, a, b); break;
            case 39: fn_424660(obj, esi, a, b); break;
            case 43: fn_424780(obj, esi, a, b); break;
            case 44: fn_424860(obj, esi, a, b); break;
        }
    }
    return esi;
}

typedef struct POLY_FT4 {
    unsigned int tag;       /* 0x00 */
    unsigned char r0;       /* 0x04 */
    unsigned char g0;       /* 0x05 */
    unsigned char b0;       /* 0x06 */
    unsigned char code;     /* 0x07 */
    short x0;               /* 0x08 */
    short y0;               /* 0x0A */
    unsigned char u0;       /* 0x0C */
    unsigned char v0;       /* 0x0D */
    unsigned short clut;    /* 0x0E */
    short x1;               /* 0x10 */
    short y1;               /* 0x12 */
    unsigned char u1;       /* 0x14 */
    unsigned char v1;       /* 0x15 */
    unsigned short tpage;   /* 0x16 */
    short x2;               /* 0x18 */
    short y2;               /* 0x1A */
    unsigned char u2;       /* 0x1C */
    unsigned char v2;       /* 0x1D */
    unsigned short pad1e;   /* 0x1E */
    short x3;               /* 0x20 */
    short y3;               /* 0x22 */
    unsigned char u3;       /* 0x24 */
    unsigned char v3;       /* 0x25 */
    unsigned short pad26;   /* 0x26 */
} POLY_FT4; /* 0x28 */

typedef struct POLY_FT3 {
    unsigned int tag;       /* 0x00 */
    unsigned char r0;       /* 0x04 */
    unsigned char g0;       /* 0x05 */
    unsigned char b0;       /* 0x06 */
    unsigned char code;     /* 0x07 */
    short x0;               /* 0x08 */
    short y0;               /* 0x0A */
    unsigned char u0;       /* 0x0C */
    unsigned char v0;       /* 0x0D */
    unsigned short clut;    /* 0x0E */
    short x1;               /* 0x10 */
    short y1;               /* 0x12 */
    unsigned char u1;       /* 0x14 */
    unsigned char v1;       /* 0x15 */
    unsigned short tpage;   /* 0x16 */
    short x2;               /* 0x18 */
    short y2;               /* 0x1A */
    unsigned char u2;       /* 0x1C */
    unsigned char v2;       /* 0x1D */
    unsigned short pad1e;   /* 0x1E */
} POLY_FT3; /* 0x20 */

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct QuadDesc {
    unsigned char pad00[3]; /* 0x00..0x02 */
    unsigned char code;     /* 0x03 */
    unsigned int  uv0;      /* 0x04 */
    unsigned int  uv1;      /* 0x08 */
    unsigned short uv2;     /* 0x0C */
    unsigned char v0;       /* 0x0E */
    unsigned char v1;       /* 0x0F */
    unsigned short uv3;     /* 0x10 */
    unsigned char v2;       /* 0x12 */
    unsigned char v3;       /* 0x13 */
    unsigned char pad14[4]; /* 0x14..0x17 */
} QuadDesc; /* 0x18 */

typedef struct TriDesc {
    unsigned char pad00[3]; /* 0x00..0x02 */
    unsigned char code;     /* 0x03 */
    unsigned int  uv0;      /* 0x04 */
    unsigned int  uv1;      /* 0x08 */
    unsigned short uv2;     /* 0x0C */
    unsigned char pad0e[2]; /* 0x0E..0x0F */
    unsigned char v0;       /* 0x10 */
    unsigned char v1;       /* 0x11 */
    unsigned char v2;       /* 0x12 */
    unsigned char pad13;    /* 0x13 */
} TriDesc; /* 0x14 */

typedef struct MeshData {
    unsigned char count0;   /* 0x00 */
    unsigned char count1;   /* 0x01 */
    unsigned char pad02[6];
    SVector *verts;         /* 0x08 */
    unsigned char pad0c[8];
    TriDesc *tris;          /* 0x14 */
    QuadDesc *quads;        /* 0x18 */
} MeshData;

typedef struct ParamA {
    unsigned char pad00[0x38];
    MeshData *mesh;         /* 0x38 */
} ParamA;

typedef struct ParamB {
    unsigned char pad00[0x2c];
    short sx;               /* 0x2c */
    short sy;               /* 0x2e */
    short sz;               /* 0x30 */
    unsigned char pad32[4];
    short clutIdx;          /* 0x36 */
} ParamB;

extern POLY_FT4 *g_00a2d7cc;
extern POLY_FT3 *g_00a2d7d0;
extern int g_00a2d7e0;
extern int g_00a2d7e4;
extern int g_00a2da50;
extern unsigned short g_00a31f94[][8];

extern void __fastcall fn_454d20(int otEntry, void *poly);
extern int __fastcall fn_458c60(SVector *p0, SVector *p1, SVector *p2,
                                short *o0, short *o1, short *o2,
                                int *pFlag1, int *avgOut, int *pFlag2);
extern int __fastcall fn_458de0(SVector *p0, SVector *p1, SVector *p2, SVector *p3,
                                short *o0, short *o1, short *o2, short *o3,
                                int *pFlag1, int *avgOut, int *pFlag2);
extern int __fastcall fn_459ee0(void);

void __fastcall t_4250b0(ParamB *b, ParamA *a, int otBase, unsigned int rgbCode, int useShade)
{
    MeshData *mesh;
    short clutIdx;
    int sx, sy, sz;
    SVector *verts;
    TriDesc *tris;
    QuadDesc *quads;
    int i;
    int avgZ;
    int flagOut;
    SVector v[4];

    mesh = a->mesh;
    clutIdx = b->clutIdx;
    verts = mesh->verts;
    quads = mesh->quads;
    tris = mesh->tris;
    sx = b->sx;
    sy = b->sy;
    sz = b->sz;

    for (i = 0; i < (int)mesh->count1; i++, quads++) {
        v[0].vx = (short)((verts[quads->v0].vx * sx) >> 8);
        v[1].vx = (short)((verts[quads->v1].vx * sx) >> 8);
        v[3].vx = (short)((verts[quads->v3].vx * sx) >> 8);
        v[2].vx = (short)((verts[quads->v2].vx * sx) >> 8);

        v[0].vy = (short)((verts[quads->v0].vy * sy) >> 8);
        v[1].vy = (short)((verts[quads->v1].vy * sy) >> 8);
        v[3].vy = (short)((verts[quads->v3].vy * sy) >> 8);
        v[2].vy = (short)((verts[quads->v2].vy * sy) >> 8);

        v[0].vz = (short)((verts[quads->v0].vz * sz) >> 8);
        v[1].vz = (short)((verts[quads->v1].vz * sz) >> 8);
        v[3].vz = (short)((verts[quads->v3].vz * sz) >> 8);
        v[2].vz = (short)((verts[quads->v2].vz * sz) >> 8);

        if (fn_458de0(&v[0], &v[1], &v[3], &v[2],
                      &g_00a2d7cc->x0, &g_00a2d7cc->x1, &g_00a2d7cc->x2, &g_00a2d7cc->x3,
                      &flagOut, &avgZ, &flagOut) > 0) {
            int band;
            if (g_00a2d7e4 == 0x310)
                break;

            if (avgZ < 0)
                avgZ = 0;
            if (avgZ > 0x7ff)
                avgZ = 0x7ff;

            g_00a2d7cc->code = 0x2c;
            *(unsigned int *)&g_00a2d7cc->r0 = rgbCode;
            g_00a2d7cc->code = quads->code;
            *(unsigned int *)&g_00a2d7cc->u0 = quads->uv0;
            *(unsigned int *)&g_00a2d7cc->u1 = quads->uv1;
            *(unsigned short *)&g_00a2d7cc->u2 = quads->uv2;
            *(unsigned short *)&g_00a2d7cc->u3 = quads->uv3;

            if (useShade != 0) {
                if (fn_459ee0() != 0) {
                    band = 0;
                    g_00a2d7cc->clut = g_00a31f94[clutIdx][0];
                } else if (g_00a2da50 != 0) {
                    band = avgZ - 0x17d;
                    if (band > 0) {
                        if (band > 0x1c0)
                            band = 7;
                        else
                            band >>= 6;
                        g_00a2d7cc->clut = g_00a31f94[clutIdx][band];
                    } else {
                        band = 0;
                        g_00a2d7cc->clut = g_00a31f94[clutIdx][0];
                    }
                } else {
                    band = 0;
                    g_00a2d7cc->clut = g_00a31f94[clutIdx][0];
                }
                if ((g_00a2d7cc->code & 2) && avgZ > 0x17d) {
                    g_00a2d7cc->r0 = (unsigned char)(((8 - band) * g_00a2d7cc->r0) / 8);
                    g_00a2d7cc->g0 = (unsigned char)(((8 - band) * g_00a2d7cc->g0) / 8);
                    g_00a2d7cc->b0 = (unsigned char)(((8 - band) * g_00a2d7cc->b0) / 8);
                }
            } else {
                g_00a2d7cc->clut = clutIdx;
            }

            fn_454d20(otBase + avgZ * 4, g_00a2d7cc);
            g_00a2d7cc++;
            g_00a2d7e4++;
        }
    }

    for (i = 0; i < (int)mesh->count0; i++, tris++) {
        v[0].vx = (short)((verts[tris->v0].vx * sx) >> 8);
        v[1].vx = (short)((verts[tris->v1].vx * sx) >> 8);
        v[2].vx = (short)((verts[tris->v2].vx * sx) >> 8);

        v[0].vy = (short)((verts[tris->v0].vy * sy) >> 8);
        v[1].vy = (short)((verts[tris->v1].vy * sy) >> 8);
        v[2].vy = (short)((verts[tris->v2].vy * sy) >> 8);

        v[0].vz = (short)((verts[tris->v0].vz * sz) >> 8);
        v[1].vz = (short)((verts[tris->v1].vz * sz) >> 8);
        v[2].vz = (short)((verts[tris->v2].vz * sz) >> 8);

        if (fn_458c60(&v[0], &v[1], &v[2],
                      &g_00a2d7d0->x0, &g_00a2d7d0->x1, &g_00a2d7d0->x2,
                      &flagOut, &avgZ, &flagOut) > 0) {
            int band;
            if (g_00a2d7e0 == 0x280)
                break;

            if (avgZ < 0)
                avgZ = 0;
            if (avgZ > 0x7ff)
                avgZ = 0x7ff;

            g_00a2d7d0->code = 0x24;
            *(unsigned int *)&g_00a2d7d0->r0 = rgbCode;
            g_00a2d7d0->code = tris->code;
            *(unsigned int *)&g_00a2d7d0->u0 = tris->uv0;
            *(unsigned int *)&g_00a2d7d0->u1 = tris->uv1;
            *(unsigned short *)&g_00a2d7d0->u2 = tris->uv2;

            if (useShade != 0) {
                if (fn_459ee0() != 0) {
                    band = 0;
                    g_00a2d7d0->clut = g_00a31f94[clutIdx][0];
                } else if (g_00a2da50 != 0) {
                    band = avgZ - 0x17d;
                    if (band > 0) {
                        if (band > 0x1c0)
                            band = 7;
                        else
                            band >>= 6;
                        g_00a2d7d0->clut = g_00a31f94[clutIdx][band];
                    } else {
                        band = 0;
                        g_00a2d7d0->clut = g_00a31f94[clutIdx][0];
                    }
                } else {
                    band = 0;
                    g_00a2d7d0->clut = g_00a31f94[clutIdx][0];
                }
                if ((g_00a2d7d0->code & 2) && avgZ > 0x17d) {
                    g_00a2d7d0->r0 = (unsigned char)(((8 - band) * g_00a2d7d0->r0) / 8);
                    g_00a2d7d0->g0 = (unsigned char)(((8 - band) * g_00a2d7d0->g0) / 8);
                    g_00a2d7d0->b0 = (unsigned char)(((8 - band) * g_00a2d7d0->b0) / 8);
                }
            } else {
                g_00a2d7d0->clut = clutIdx;
            }

            fn_454d20(otBase + avgZ * 4, g_00a2d7d0);
            g_00a2d7d0++;
            g_00a2d7e0++;
        }
    }
}
