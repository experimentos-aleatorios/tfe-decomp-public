/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00416690..0x004170a0 (TU 11, GAME, 2569 B code).
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 * __fastcall: ecx = mesh, edx = origin, stack = idx, slot, mode.
 * Sibling of t_4160f0 / t_4170a0 in the same TU: walks the 512-entry
 * S0/S1/S2 pools, projects averaged vertices with distance scaling and
 * fills draw records; returns the advanced pool index.
 */
#include <windows.h>
#include <dsound.h>


typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct S0_4170a0 {
    unsigned int dw0;
    int dw4;
    unsigned int dw8;
    short wC;
    short padE;
    short active;
    short w12;
} S0_4170a0;

typedef struct S1b_4170a0 {
    SVector v0;
    SVector v1;
    SVector v2;
    SVector v3;
} S1b_4170a0;

typedef struct S2_4170a0 {
    int vx;
    int vy;
    int vz;
    int padC;
} S2_4170a0;

typedef union FacePair8 {
    int dw;
    struct {
        unsigned short lo;
        unsigned short hi;
    } w;
} FacePair8;

typedef struct Face4170a0 {
    unsigned char pad0[3];
    unsigned char flags;
    int dw4;
    FacePair8 pair8;
    unsigned short wC;
    unsigned char idx0;
    unsigned char idx1;
    unsigned short w10;
    unsigned char idx4;
    unsigned char idx5;
    int tail;
} Face4170a0;

typedef struct Mesh4170a0 {
    unsigned char pad0;
    unsigned char face_count;
    unsigned char pad2[6];
    SVector *verts;
    unsigned char padC[0xc];
    Face4170a0 *faces;
} Mesh4170a0;

extern S0_4170a0 g_00a605e0[512];
extern S1b_4170a0 g_00a62de0[512];
extern S2_4170a0 g_00a66de0[512];
extern unsigned int g_00a36600;
extern unsigned int g_00a365e4;
extern int g_00a60110;
extern short g_00a68f60[32];
extern int g_00a68fa0;
extern unsigned int g_00a68fa8;

extern int __fastcall fn_418d80(void);
extern int __fastcall fn_41ae40(int x);

int __fastcall t_416690(Mesh4170a0 *mesh, SVector *origin, int idx, int slot, int mode)
{
    S2_4170a0 *s2;
    int flag1;
    int dx;
    int dy;
    int dist;
    int dz;
    int scale;
    int i;
    SVector center;
    SVector *verts;
    Face4170a0 *face;
    S0_4170a0 *s0;
    S1b_4170a0 *s1;
    unsigned int g1;
    unsigned int g0;

    verts = mesh->verts;
    face = mesh->faces;
    s0 = &g_00a605e0[idx];
    s2 = &g_00a66de0[idx];
    s1 = &g_00a62de0[idx];
    i = 0;
    g0 = ((g_00a36600 & 0xffff) << 16) + 0x8000;
    g1 = ((g_00a365e4 & 0xffff) << 16) + 0x8020;

    for (i = 0; i < mesh->face_count; i++) {
        if (mode & 2) {
            if (s0 == &g_00a605e0[512])
                return idx;
            while (s0->active != 0) {
                s0++;
                s2++;
                s1++;
                idx++;
                if (s0 == &g_00a605e0[512])
                    return idx;
            }

            s1->v0.vx = verts[face->idx0].vx;
            s1->v0.vy = verts[face->idx0].vy;
            s1->v0.vz = verts[face->idx0].vz;
            s1->v1.vx = verts[face->idx1].vx;
            s1->v1.vy = verts[face->idx1].vy;
            s1->v1.vz = verts[face->idx1].vz;
            s1->v2.vx = verts[face->idx4].vx;
            s1->v2.vy = verts[face->idx4].vy;
            s1->v2.vz = verts[face->idx4].vz;
            s1->v3.vx = verts[face->idx5].vx;
            s1->v3.vy = verts[face->idx5].vy;
            s1->v3.vz = verts[face->idx5].vz;

            center.vx = (short)((s1->v0.vx + s1->v2.vx + s1->v1.vx) / 3);
            center.vy = (short)((s1->v1.vy + s1->v2.vy + s1->v0.vy) / 3);
            center.vz = (short)((s1->v1.vz + s1->v2.vz + s1->v0.vz) / 3);

            dx = center.vx - origin->vx;
            dy = center.vy - origin->vy;
            dz = center.vz - origin->vz;

            dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
            {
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
            }
            s2->vx <<= 1;
            s2->vy <<= 1;
            s2->vz <<= 1;

            s0->dw0 = 0x2e808080;
            s0->dw4 = g0;
            s0->dw8 = g1;
            s0->wC = 0xa000;
            s0->padE = 0xa020;
            s0->active = 3;
            s0->w12 = (short)slot;
            {
                short *slot_ptr = &g_00a68f60[slot];
                g_00a68fa0++;
                (*slot_ptr)++;
            }
        }

        if (s0 == &g_00a605e0[512])
            return idx;
        while (s0->active != 0) {
            s0++;
            s2++;
            s1++;
            idx++;
            if (s0 == &g_00a605e0[512])
                return idx;
        }

        s1->v0.vx = verts[face->idx0].vx;
        s1->v0.vy = verts[face->idx0].vy;
        s1->v0.vz = verts[face->idx0].vz;
        s1->v1.vx = verts[face->idx1].vx;
        s1->v1.vy = verts[face->idx1].vy;
        s1->v1.vz = verts[face->idx1].vz;
        s1->v2.vx = verts[face->idx4].vx;
        s1->v2.vy = verts[face->idx4].vy;
        s1->v2.vz = verts[face->idx4].vz;

        if (i & 1) {
            s1->v3.vx = verts[face->idx5].vx;
            s1->v3.vy = verts[face->idx5].vy;
            s1->v3.vz = verts[face->idx5].vz;

            center.vx = (short)((s1->v0.vx + s1->v2.vx + s1->v1.vx) / 3);
            center.vy = (short)((s1->v1.vy + s1->v2.vy + s1->v0.vy) / 3);
            center.vz = (short)((s1->v1.vz + s1->v2.vz + s1->v0.vz) / 3);

            dx = center.vx - origin->vx;
            dy = center.vy - origin->vy;
            dz = center.vz - origin->vz;

            dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
            {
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
            }

            s0->dw0 = g_00a68fa8;
            s0->dw0 |= 0x2c000000;
            s0->dw0 |= (face->flags & 2) << 24;
            s0->dw4 = face->dw4;
            s0->dw8 = face->pair8.dw;
            s0->wC = face->wC;
            s0->padE = face->w10;
            s0->active = 3;
        } else {
            center.vx = (short)((s1->v0.vx + s1->v2.vx + s1->v1.vx) / 3);
            center.vy = (short)((s1->v1.vy + s1->v2.vy + s1->v0.vy) / 3);
            center.vz = (short)((s1->v1.vz + s1->v2.vz + s1->v0.vz) / 3);

            dx = center.vx - origin->vx;
            dy = center.vy - origin->vy;
            dz = center.vz - origin->vz;

            dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
            {
                scale = (fn_418d80() & 0x3f) - dist + g_00a60110;
                flag1 = mode & 1;
                if (flag1) {
                    s2->vx = (scale * dx / dist) >> 4;
                    s2->vy = 0;
                    s2->vz = 0;
                } else {
                    s2->vx = (scale * dx / dist) / 4 + 20;
                    s2->vy = (scale * dy / dist) / 4;
                    s2->vz = (scale * dz / dist) / 4;
                }
            }

            s0->dw0 = g_00a68fa8;
            s0->dw0 |= 0x24000000;
            s0->dw0 |= (face->flags & 2) << 24;
            s0->dw4 = face->dw4;
            s0->dw8 = face->pair8.dw;
            s0->wC = face->wC;
            s0->active = 2;
            s0->w12 = (short)slot;
            {
                short *slot_ptr = &g_00a68f60[slot];
                g_00a68fa0++;
                (*slot_ptr)++;
            }

            if (s0 == &g_00a605e0[512])
                return idx;
            while (s0->active != 0) {
                s0++;
                s2++;
                s1++;
                idx++;
                if (s0 == &g_00a605e0[512])
                    return idx;
            }

            s1->v0.vx = verts[face->idx0].vx;
            s1->v0.vy = verts[face->idx0].vy;
            s1->v0.vz = verts[face->idx0].vz;
            s1->v1.vx = verts[face->idx4].vx;
            s1->v1.vy = verts[face->idx4].vy;
            s1->v1.vz = verts[face->idx4].vz;
            s1->v2.vx = verts[face->idx5].vx;
            s1->v2.vy = verts[face->idx5].vy;
            s1->v2.vz = verts[face->idx5].vz;

            center.vx = (short)((s1->v0.vx + s1->v2.vx + s1->v1.vx) / 3);
            center.vy = (short)((s1->v1.vy + s1->v2.vy + s1->v0.vy) / 3);
            center.vz = (short)((s1->v1.vz + s1->v2.vz + s1->v0.vz) / 3);

            dx = center.vx - origin->vx;
            dy = center.vy - origin->vy;
            dz = center.vz - origin->vz;

            dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
            {
                scale = (fn_418d80() & 0x3f) - dist + g_00a60110;
                if (flag1) {
                    s2->vx = (scale * dx / dist) >> 4;
                    s2->vy = 0;
                    s2->vz = 0;
                } else {
                    s2->vx = (scale * dx / dist) / 4 + 20;
                    s2->vy = (scale * dy / dist) / 4;
                    s2->vz = (scale * dz / dist) / 4;
                }
            }

            s0->dw0 = g_00a68fa8;
            s0->dw0 |= 0x24000000;
            s0->dw0 |= (face->flags & 2) << 24;
            s0->dw4 = face->dw4;
            s0->dw8 = (unsigned int)face->pair8.w.hi << 16;
            s0->dw8 |= face->wC;
            s0->wC = face->w10;
            s0->active = 2;
        }

        s0->w12 = (short)slot;
        {
            short *slot_ptr = &g_00a68f60[slot];
            g_00a68fa0++;
            (*slot_ptr)++;
        }
        face++;
    }
    return idx;
}
