#include <windows.h>
#include <dsound.h>
/*
 * src/g11/t_4170a0.c -- Clean C reconstruction of 0x004170a0 (859 B / 864 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004170a0..0x00417400 (TU 11, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Semantics: Per-face terrain/portal record builder; computes averaged
 *   vertex, distance scale, writes S0/S1/S2 records, updates global counters.
 */

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct Obj4170a0 {
    unsigned char pad0[0x24c];
    unsigned int flags;
} Obj4170a0;

typedef struct Face4170a0 {
    unsigned char pad0[3];
    unsigned char flags;
    int dw4;
    int dw8;
    short wC;
    short padE;
    unsigned char idx0;
    unsigned char idx1;
    unsigned char idx2;
    unsigned char pad13;
} Face4170a0;

typedef struct Mesh4170a0 {
    unsigned char face_count;
    unsigned char pad1[7];
    SVector *verts;
    unsigned char padC[8];
    Face4170a0 *faces;
} Mesh4170a0;

typedef struct S0_4170a0 {
    unsigned int dw0;
    int dw4;
    unsigned int dw8;
    short wC;
    short padE;
    short active;
    short w12;
} S0_4170a0;

typedef struct S1_4170a0 {
    SVector v0;
    SVector v1;
    SVector v2;
    unsigned char pad18[8];
} S1_4170a0;

typedef struct S2_4170a0 {
    int vx;
    int vy;
    int vz;
    int padC;
} S2_4170a0;

extern int g_00a60110;
extern S0_4170a0 g_00a605e0[512];
extern S1_4170a0 g_00a62de0[512];
extern S2_4170a0 g_00a66de0[512];
extern short g_00a68f60[32];
extern int g_00a68fa0;
extern unsigned int g_00a68fa8;

extern int __fastcall fn_418d80(void);
extern int __fastcall fn_41ae40(int x);

int __fastcall t_4170a0(Obj4170a0 *obj, Mesh4170a0 *mesh, SVector *origin, int idx, int slot, unsigned char mode)
{
    S2_4170a0 *s2;
    int semi_flag;
    int tpage_flag;
    int dx;
    int dy;
    int dist;
    int dz;
    int i;
    SVector center;
    SVector *verts;
    Face4170a0 *face;
    S0_4170a0 *s0;
    S1_4170a0 *s1;

    verts = mesh->verts;
    s0 = &g_00a605e0[idx];
    s2 = &g_00a66de0[idx];
    face = mesh->faces;
    s1 = &g_00a62de0[idx];

    semi_flag = 0;
    tpage_flag = 0;
    if (obj->flags & 0x20000000) {
        semi_flag = 2;
        tpage_flag = 0x20;
    }
    if (obj->flags & 0x01000000) {
        semi_flag = 2;
        tpage_flag = 0x40;
    }

    for (i = 0; i < mesh->face_count; i++, face++) {
        int scale;

        if (s0 == &g_00a605e0[512]) {
            return idx;
        }
        while (s0->active != 0) {
            s0++;
            s2++;
            s1++;
            idx++;
            if (s0 == &g_00a605e0[512]) {
                return idx;
            }
        }

        s1->v0.vx = verts[face->idx0].vx >> 2;
        s1->v0.vy = verts[face->idx0].vy >> 2;
        s1->v0.vz = verts[face->idx0].vz >> 2;
        s1->v1.vx = verts[face->idx1].vx >> 2;
        s1->v1.vy = verts[face->idx1].vy >> 2;
        s1->v1.vz = verts[face->idx1].vz >> 2;
        s1->v2.vx = verts[face->idx2].vx >> 2;
        s1->v2.vy = verts[face->idx2].vy >> 2;
        s1->v2.vz = verts[face->idx2].vz >> 2;

        center.vx = (short)((s1->v0.vx + s1->v1.vx + s1->v2.vx) / 3);
        center.vy = (short)((s1->v0.vy + s1->v1.vy + s1->v2.vy) / 3);
        center.vz = (short)((s1->v0.vz + s1->v1.vz + s1->v2.vz) / 3);

        dx = center.vx - origin->vx;
        dy = center.vy - origin->vy;
        dz = center.vz - origin->vz;

        dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
        scale = (fn_418d80() & 0x3f) - dist + g_00a60110;

        if (mode & 1) {
            s2->vx = (scale * dx / dist) >> 4;
            s2->vy = 0;
            s2->vz = 0;
        } else {
            s2->vx = (scale * dx / dist) / 4 + 20;
            s2->vy = (scale * dy / dist) / 4;
            s2->vz = (scale * dz / dist) / 4;
        }

        s0->dw0 = g_00a68fa8;
        s0->dw0 |= 0x24000000;
        s0->dw0 |= ((face->flags & 2) | semi_flag) << 24;
        s0->dw4 = face->dw4;
        s0->dw8 = face->dw8;
        s0->wC = face->wC;
        s0->active = 2;
        s0->dw8 |= (unsigned int)tpage_flag << 16;
        s0->w12 = (short)slot;
        {
            short *slot_ptr = &g_00a68f60[slot];
            g_00a68fa0++;
            (*slot_ptr)++;
        }
        s2->vx = -3;
    }
    return idx;
}
