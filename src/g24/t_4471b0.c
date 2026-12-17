#include <windows.h>
/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x004471b0 (TU 24, 659 B code / 672 B span)
 * __fastcall(ctx=ecx, src=edx, tbl=stack) ret 0x4
 * Copies mesh verts into a local scratch buffer, projects each face via
 * fn_45f2c0, builds output records in g_00a2d7d0, and advances globals.
 * Verified authentic PC.EXE @ 0x004473b8..0x004473e6: 3-way (c0|flags)&2 / 0x17d
 * branch writing field258 on all arms (PS1-to-PC port remnant).
 */
typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct MeshVert {
    short x;
    short y;
    short z;
    short pad;
} MeshVert;

typedef struct Face {
    unsigned char pad0[3];
    unsigned char flags;
    unsigned int uv0;
    unsigned int uv1;
    unsigned short uv2;
    unsigned short clut;
    unsigned char i0;
    unsigned char i1;
    unsigned char i2;
    unsigned char pad13;
} Face;

typedef struct MeshObj {
    unsigned char count0;
    char pad1[3];
    unsigned char vertCount;
    char pad5[3];
    MeshVert *verts;
    char padC[8];
    Face *faces;
} MeshObj;

typedef struct SrcObj {
    char pad0[0x38];
    MeshObj *mesh;
} SrcObj;

typedef struct Ctx4471b0 {
    char pad0[0x258];
    int field_258;
} Ctx4471b0;

typedef struct OutRec {
    int field_0;
    union {
        int field_4;
        struct {
            char pad4[3];
            unsigned char field_7;
        };
    };
    char pad8[5];
    short field_e;
    int field_10;
    int field_14;
    int field_18;
    short field_1c;
    short pad1e;
} OutRec;

extern SVector g_546b96[4];
extern int g_546bbc;
extern OutRec *g_00a2d7d0;
extern int g_00a2d7e0;
extern int g_00a2da50;
extern unsigned short g_00a31f94[][8];

extern void __fastcall fn_45f2c0(void);
extern int __fastcall fn_459ee0(void);
extern void __fastcall fn_454d20(int *tblEntry, OutRec *rec);

void __fastcall t_4471b0(Ctx4471b0 *ctx, SrcObj *src, int *tbl)
{
    MeshObj *mesh;
    MeshVert local[110];
    int field258;
    int outIdx;
    OutRec *out;
    int i;
    unsigned char c0;
    MeshVert *sv;

    mesh = src->mesh;
    if (mesh == 0) {
        return;
    }
    sv = mesh->verts;
    if (sv == 0) {
        return;
    }

    {
        MeshVert *dv;
        int n;

        n = (unsigned char)mesh->vertCount;
        dv = local;
        if (n > 0) {
            do {
                dv->x = sv->x;
                dv->y = sv->y;
                dv->z = sv->z;
                sv++;
                dv++;
                n--;
            } while (n != 0);
        }
    }

    {
        Face *faces;

        faces = mesh->faces;
        field258 = ctx->field_258;
        if (faces == 0) {
            return;
        }

        out = g_00a2d7d0;
        outIdx = g_00a2d7e0;
        {
            int cnt = (unsigned char)mesh->count0;

            if (outIdx + (int)(unsigned char)mesh->count0 >= 0x280) {
                goto done;
            }
            i = 0;
            if (cnt <= 0) {
                goto done;
            }
        }

        do {
            int i0;
            int i1;
            int i2;
            int v0w;
            int v1w;
            int v2w;
            int depth;

            i0 = faces[i].i0;
            i1 = faces[i].i1;
            i2 = faces[i].i2;

            v2w = *(int *)&local[i2];
            v1w = *(int *)&local[i1];
            v0w = *(int *)&local[i0];

            g_546b96[0].vx = *(short *)&v0w;
            g_546b96[0].vy = *((short *)&v0w + 1);
            g_546b96[1].vx = *(short *)&v1w;
            g_546b96[1].vy = *((short *)&v1w + 1);
            g_546b96[2].vx = *(short *)&v2w;
            g_546b96[2].vy = *((short *)&v2w + 1);

            fn_45f2c0();

            depth = ((int)local[i1].z + (int)local[i0].z * 2 + (int)local[i2].z) >> 2;
            if (depth < 0) {
                depth = 0;
            }
            if (depth > 0x7ff) {
                depth = 0x7ff;
            }

            if (g_546bbc > 0) {
                *(int *)((char *)out + 8) = *(int *)&local[i0];
                *(int *)((char *)out + 16) = *(int *)&local[i1];
                *(int *)((char *)out + 24) = *(int *)&local[i2];
                *(int *)((char *)out + 12) = *(int *)&faces[i].uv0;
                *(int *)((char *)out + 20) = *(int *)&faces[i].uv1;
                *(short *)((char *)out + 28) = *(short *)&faces[i].uv2;

                if (fn_459ee0() != 0) {
                    out->field_e = (short)g_00a31f94[faces[i].clut][0];
                } else if (g_00a2da50 != 0) {
                    int d;

                    d = depth - 0x17d;
                    if (d > 0) {
                        int level;

                        if (d > 0x1c0) {
                            level = 7;
                        } else {
                            level = d >> 6;
                        }
                        out->field_e = (short)g_00a31f94[faces[i].clut][level];
                    } else {
                        out->field_e = (short)g_00a31f94[faces[i].clut][0];
                    }
                } else {
                    out->field_e = (short)g_00a31f94[faces[i].clut][0];
                }

                if ((c0 | faces[i].flags) & 2) {
                    if (depth > 0x17d) {
                        out->field_4 = field258;
                    } else {
                        out->field_4 = field258;
                    }
                } else {
                    out->field_4 = field258;
                }

                out->field_7 = faces[i].flags;
                fn_454d20(&tbl[depth], out);
                out = (OutRec *)((char *)out + 0x20);
                outIdx++;
            }

            i++;
        } while (i < (unsigned char)mesh->count0);
    }

done:
    g_00a2d7d0 = out;
    g_00a2d7e0 = outIdx;
}
