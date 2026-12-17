/* PORT NOTES: PC.EXE 0x00417400 -- draw-list emitter for one input record.
   MSVC 5.0 SP3 /O2 /Gr, __fastcall. Faithful reconstruction from target disasm. */
#include <windows.h>

typedef struct Vtx { short x, y, z, pad; } Vtx;
typedef struct XformVert { short v[16]; } XformVert;
typedef struct OutSlot { int x, y, z, pad; } OutSlot;
typedef struct DrawRec {
    unsigned int f00;
    unsigned int f04;
    unsigned int f08;
    unsigned short f0c;
    unsigned short f0e;
    unsigned short f10;
    unsigned short f12;
} DrawRec;
typedef union Rec08 { unsigned int d; struct { unsigned short lo, hi; } w; } Rec08;
typedef union Rec00 { unsigned int d; struct { unsigned char b0, b1, b2, b3; } b; } Rec00;
typedef struct InRec {
    Rec00 f00;
    unsigned int f04;
    Rec08 f08;
    unsigned short f0c;
    unsigned char f0e;
    unsigned char f0f;
    unsigned short f10;
    unsigned char f12;
    unsigned char f13;
    unsigned char pad14[0x1c];
} InRec;
typedef struct InDesc {
    unsigned char pad00[1];
    unsigned char count;
    unsigned char pad02[6];
    Vtx *verts;
    unsigned char pad0c[0xc];
    InRec *recs;
} InDesc;
typedef struct Ctx { unsigned char pad00[0x24c]; unsigned int flags24c; } Ctx;
typedef struct Vec3s { short x, y, z; } Vec3s;

extern DrawRec g_00a605e0[];
extern XformVert g_00a62de0[];
extern OutSlot g_00a66de0[];
extern unsigned short g_00a68f60[];
extern int g_00a68fa0;
extern int g_00a68fa8;
extern int g_00a60110;
extern int __fastcall fn_418d80(void);
extern int __fastcall fn_41ae40(int x);

unsigned int __fastcall t_417400(Ctx *ctx, InDesc *desc, Vec3s *refPt,
                                 unsigned int index, unsigned int slotId,
                                 unsigned int flags)
{
    DrawRec *out;
    OutSlot *os;
    XformVert *xv;
    Vtx *verts;
    InRec *rec;
    unsigned int ctxFlags;
    int dx;
    int dy;
    int dist;
    int dz;
    int f24;
    int f28;
    int i;
    int flagLatch;
    Vec3s avg;
    int val;

    ctxFlags = ctx->flags24c;
    verts = desc->verts;
    rec = desc->recs;
    out = &g_00a605e0[index];
    os = &g_00a66de0[index];
    xv = &g_00a62de0[index];

    f24 = 0;
    f28 = 0;
    if (ctxFlags & 0x20000000u) {
        f24 = 2;
        f28 = 0x20;
    }
    if (ctxFlags & 0x01000000u) {
        f24 = 2;
        f28 = 0x40;
    }

    i = 0;
    while (i < (int)desc->count) {
        if (out == (DrawRec *)g_00a62de0) return index;
        if (out->f10 != 0) {
            do {
                out++;
                os++;
                xv++;
                index++;
                if (&out->f10 == (unsigned short *)((char *)g_00a62de0 + 0x10)) return index;
            } while (out->f10 != 0);
        }

        xv->v[0] = verts[rec->f0e].x >> 2;
        xv->v[1] = verts[rec->f0e].y >> 2;
        xv->v[2] = verts[rec->f0e].z >> 2;
        xv->v[4] = verts[rec->f0f].x >> 2;
        xv->v[5] = verts[rec->f0f].y >> 2;
        xv->v[6] = verts[rec->f0f].z >> 2;
        xv->v[8] = verts[rec->f12].x >> 2;
        xv->v[9] = verts[rec->f12].y >> 2;
        xv->v[10] = verts[rec->f12].z >> 2;

        if (i & 1) {
            xv->v[12] = verts[rec->f13].x >> 2;
            xv->v[13] = verts[rec->f13].y >> 2;
            xv->v[14] = verts[rec->f13].z >> 2;

            avg.x = (xv->v[0] + xv->v[4] + xv->v[8]) / 3;
            avg.y = (xv->v[5] + xv->v[9] + xv->v[1]) / 3;
            avg.z = (xv->v[10] + xv->v[6] + xv->v[2]) / 3;
            dx = avg.x - refPt->x;
            dy = avg.y - refPt->y;
            dz = avg.z - refPt->z;
            dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
            val = (fn_418d80() & 0x3f) - dist; val += g_00a60110;

            if (flags & 1) {
                os->x = val * dx / dist >> 4;
                os->y = 0;
                os->z = 0;
            } else {
                os->x = val * dx / dist / 4 + 20;
                os->y = val * dy / dist / 4;
                os->z = val * dz / dist / 4;
            }

            out->f00 = (f24 << 24) | rec->f00.d;
            out->f04 = rec->f04;
            out->f08 = rec->f08.d;
            out->f0c = rec->f0c;
            out->f0e = rec->f10;
            out->f08 |= f28 << 16;
            out->f10 = 3;
            out->f12 = (unsigned short)slotId;
            {
                short *slot_ptr = &g_00a68f60[slotId];
                g_00a68fa0++;
                (*slot_ptr)++;
            }
            os->x = -3;
        } else {
            avg.x = (xv->v[0] + xv->v[4] + xv->v[8]) / 3;
            avg.y = (xv->v[5] + xv->v[9] + xv->v[1]) / 3;
            avg.z = (xv->v[10] + xv->v[6] + xv->v[2]) / 3;
            dx = avg.x - refPt->x;
            dy = avg.y - refPt->y;
            dz = avg.z - refPt->z;
            dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
            val = (fn_418d80() & 0x3f) - dist; val += g_00a60110;
            flagLatch = flags & 1;

            if (flagLatch) {
                os->x = val * dx / dist >> 4;
                os->y = 0;
                os->z = 0;
            } else {
                os->x = val * dx / dist / 4 + 20;
                os->y = val * dy / dist / 4;
                os->z = val * dz / dist / 4;
            }

            out->f00 = g_00a68fa8;
            out->f00 |= 0x24000000u;
            out->f00 |= (rec->f00.b.b3 & 2) << 24;
            out->f00 |= f24 << 24;
            out->f04 = rec->f04;
            out->f08 = rec->f08.d;
            out->f0c = rec->f0c;
            out->f08 |= f28 << 16;
            out->f10 = 2;
            out->f12 = (unsigned short)slotId;
            os->x = -3;
            g_00a68fa0++;
            g_00a68f60[slotId]++;

            if (out == (DrawRec *)g_00a62de0) return index;
            if (out->f10 != 0) {
                do {
                    out++;
                    os++;
                    xv++;
                    index++;
                    if (&out->f10 == (unsigned short *)((char *)g_00a62de0 + 0x10)) return index;
                } while (out->f10 != 0);
            }

            xv->v[0] = verts[rec->f0e].x >> 2;
            xv->v[1] = verts[rec->f0e].y >> 2;
            xv->v[2] = verts[rec->f0e].z >> 2;
            xv->v[4] = verts[rec->f12].x >> 2;
            xv->v[5] = verts[rec->f12].y >> 2;
            xv->v[6] = verts[rec->f12].z >> 2;
            xv->v[8] = verts[rec->f13].x >> 2;
            xv->v[9] = verts[rec->f13].y >> 2;
            xv->v[10] = verts[rec->f13].z >> 2;

            avg.x = (xv->v[0] + xv->v[4] + xv->v[8]) / 3;
            avg.y = (xv->v[5] + xv->v[9] + xv->v[1]) / 3;
            avg.z = (xv->v[10] + xv->v[6] + xv->v[2]) / 3;
            dx = avg.x - refPt->x;
            dy = avg.y - refPt->y;
            dz = avg.z - refPt->z;
            dist = fn_41ae40(dx * dx + dy * dy + dz * dz);
            val = (fn_418d80() & 0x3f) - dist; val += g_00a60110;

            if (flagLatch) {
                os->x = val * dx / dist >> 4;
                os->y = 0;
                os->z = 0;
            } else {
                os->x = val * dx / dist / 4 + 20;
                os->y = val * dy / dist / 4;
                os->z = val * dz / dist / 4;
            }

            out->f00 = g_00a68fa8;
            out->f00 |= 0x24000000u;
            out->f00 |= (rec->f00.b.b3 & 2) << 24;
            out->f00 |= f24 << 24;
            out->f04 = rec->f04;
            out->f08 = rec->f08.w.hi << 16;
            out->f08 |= rec->f0c;
            out->f0c = rec->f10;
            out->f08 |= f28 << 16;
            out->f10 = 2;
            out->f12 = (unsigned short)slotId;
            {
                short *slot_ptr = &g_00a68f60[slotId];
                g_00a68fa0++;
                (*slot_ptr)++;
            }
            os->x = -3;
        }

        i += 2;
        rec++;
    }
    return index;
}
