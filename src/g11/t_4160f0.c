#include <windows.h>
#include <dsound.h>
/* PORT NOTES
 * t_4160f0 (r_4160f0): particle/sprite slot spawner, sibling of t_4170a0.
 * Walks the 512-entry slot pool until a free entry is found, projects the
 * centroid of the triangle described by the face record's three vertex
 * indices, aims it from the supplied origin and fills the slot.  On odd
 * iterations, when mode bit 1 is set, a second slot is emitted with fixed
 * attributes.
 */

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

extern int g_00a60110;
extern S0_4170a0 g_00a605e0[512];
extern S1_4170a0 g_00a62de0[512];
extern S2_4170a0 g_00a66de0[512];
extern unsigned int g_00a36600;
extern unsigned int g_00a365e4;
extern short g_00a68f60[32];
extern int g_00a68fa0;
extern unsigned int g_00a68fa8;

extern int __fastcall fn_418d80(void);
extern int __fastcall fn_41ae40(int x);

int __fastcall t_4160f0(Mesh4170a0 *mesh, SVector *origin, int idx, int slot, int mode)
{
    S2_4170a0 *s2;
    int flag;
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
    S1_4170a0 *s1;
    unsigned int g0;
    unsigned int g1;

    verts = mesh->verts;
    s0 = &g_00a605e0[idx];
    s2 = &g_00a66de0[idx];
    face = mesh->faces;
    s1 = &g_00a62de0[idx];
    g0 = ((g_00a36600 & 0xffff) << 16) + 0x8000;
    g1 = ((g_00a365e4 & 0xffff) << 16) + 0x8020;

    for (i = 0; i < mesh->face_count; i++, face++) {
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

        s1->v0.vx = verts[face->idx0].vx;
        s1->v0.vy = verts[face->idx0].vy;
        s1->v0.vz = verts[face->idx0].vz;
        s1->v1.vx = verts[face->idx1].vx;
        s1->v1.vy = verts[face->idx1].vy;
        s1->v1.vz = verts[face->idx1].vz;
        s1->v2.vx = verts[face->idx2].vx;
        s1->v2.vy = verts[face->idx2].vy;
        s1->v2.vz = verts[face->idx2].vz;

        center.vx = (short)((s1->v0.vx + s1->v1.vx + s1->v2.vx) / 3);
        center.vy = (short)((s1->v0.vy + s1->v1.vy + s1->v2.vy) / 3);
        center.vz = (short)((s1->v0.vz + s1->v1.vz + s1->v2.vz) / 3);

        dx = center.vx - origin->vx;
        dy = center.vy - origin->vy;
        dz = center.vz - origin->vz;

        dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
        {
            scale = (fn_418d80() & 0x3f) - dist + g_00a60110;

            flag = mode & 1;
            if (flag) {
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
        s0->dw8 = face->dw8;
        s0->wC = face->wC;
        s0->w12 = (short)slot;
        s0->active = 2;
        {
            short *slot_ptr = &g_00a68f60[slot];
            g_00a68fa0++;
            (*slot_ptr)++;
        }

        if ((i & 1) && (mode & 2)) {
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

            s1->v0.vx = verts[face->idx0].vx;
            s1->v0.vy = verts[face->idx0].vy;
            s1->v0.vz = verts[face->idx0].vz;
            s1->v1.vx = verts[face->idx1].vx;
            s1->v1.vy = verts[face->idx1].vy;
            s1->v1.vz = verts[face->idx1].vz;
            s1->v2.vx = verts[face->idx2].vx;
            s1->v2.vy = verts[face->idx2].vy;
            s1->v2.vz = verts[face->idx2].vz;

            center.vx = (short)((s1->v0.vx + s1->v1.vx + s1->v2.vx) / 3);
            center.vy = (short)((s1->v0.vy + s1->v1.vy + s1->v2.vy) / 3);
            center.vz = (short)((s1->v0.vz + s1->v1.vz + s1->v2.vz) / 3);

            dx = center.vx - origin->vx;
            dy = center.vy - origin->vy;
            dz = center.vz - origin->vz;

            dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
            {
                scale = (fn_418d80() & 0x3f) - dist + g_00a60110;

                if (flag) {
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

            s0->active = 2;
            s0->w12 = (short)slot;
            s0->dw0 = 0x26808080;
            s0->dw4 = g0;
            s0->dw8 = g1;
            s0->wC = 0xa000;
            {
                short *slot_ptr = &g_00a68f60[slot];
                g_00a68fa0++;
                (*slot_ptr)++;
            }
        }
    }
    return idx;
}
