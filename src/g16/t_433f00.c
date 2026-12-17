#define WIN32_LEAN_AND_MEAN
#include <windows.h>
/*
 * src/g16/t_433f00.c -- Clean C reconstruction of 0x00433f00..0x004341d0 (TU 16, GAME)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00433f00..0x004341d0 (714 B code / 720 B span, TU 16, GAME).
 * - Semantics: Walks the 48 slot/flag pairs of SelfObj. For each occupied slot whose
 *   flag word has bit 0x80 set and bits 0x3f00 clear and whose sub-entity has flag5 & 2,
 *   reserves an entry in the contiguous SlotTable at g_00a68de0, copies the entity
 *   position (out) and default scale (0x4000, 0x4000, 0), derives the vertex bbox center
 *   and bounding radius (matching original Kalisto Y/Z shift from minX/maxX), calls
 *   fn_4170a0 / fn_417400, and marks the slot with 0x2000. Returns 1 if any qualifying
 *   slot was seen (or exits via bare C89 return when all 16 table entries are full).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct SelfObj {
    unsigned char pad_00[0x30];
    void         *slots[0x30];           /* 0x30 */
    short         flags[0x30];           /* 0xf0 */
    unsigned char pad_150[0x24c - 0x150];
    unsigned int  d24c;
    unsigned char pad_250[0x258 - 0x250];
    int           d258;
    unsigned char pad_25c[0x2b6 - 0x25c];
    short         w2b6;
} SelfObj;

typedef struct Sub {
    unsigned char b0;
    unsigned char b1;
    unsigned char pad2[2];
    unsigned char count;                 /* 0x04 */
    unsigned char flag5;                 /* 0x05 */
    unsigned char pad6[2];
    short        *verts;                 /* 0x08 */
    unsigned char pad0c[0x14 - 0x0c];
    int           f14;
    int           f18;
} Sub;

typedef struct SVECTOR {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

typedef struct SlotTable {
    SVECTOR pos[16];                     /* +0x000 = 0x00a68de0 */
    SVECTOR scale[16];                   /* +0x080 = 0x00a68e60 */
    int     f1[16];                      /* +0x100 = 0x00a68ee0 */
    int     f2[16];                      /* +0x140 = 0x00a68f20 */
    short   used[16];                    /* +0x180 = 0x00a68f60 */
    short   z[16];                       /* +0x1a0 = 0x00a68f80 */
    int     extentBase;                  /* +0x1c0 = 0x00a68fa0 */
    int     pad1c4;                      /* +0x1c4 = 0x00a68fa4 */
    int     d258;                        /* +0x1c8 = 0x00a68fa8 */
} SlotTable;

extern SlotTable g_00a68de0;
extern int       g_00a60110;

extern void __fastcall fn_40c460(void *entity, SVECTOR *out);
extern int  __fastcall fn_41ae40(int x);
extern int  __fastcall fn_4170a0(SelfObj *self, Sub *sub, SVECTOR *vec, int acc, int si, int z);
extern int  __fastcall fn_417400(SelfObj *self, Sub *sub, SVECTOR *vec, int acc, int si, int z);

int __fastcall t_433f00(SelfObj *self)
{
    int       acc;
    short    *flagPtr;
    int       minX;
    int       minY, minZ;
    int       maxY, maxZ;
    void    **slotPtr;
    int       i;
    int       result;
    SelfObj  *selfSave;
    Sub      *subSave;
    short    *vp;
    int       vpCount;
    SVECTOR   scale;
    SVECTOR   vec;
    SVECTOR   out;

    void  *ent;
    short  fw;
    Sub   *sub;
    int    extent;
    int    si;
    short *v;
    int    count;
    int    maxX;

    scale.vx = 0x4000;
    scale.vy = 0x4000;
    acc = 0;
    scale.vz = 0;
    i = 0;
    result = 0;
    selfSave = self;
    flagPtr = self->flags;
    slotPtr = self->slots;

    while (i < 0x30) {
        ent = *slotPtr;
        if (ent != 0) {
            fw = *flagPtr;
            if ((fw & 0x80) != 0 && (fw & 0x3f00) == 0) {
                sub = *(Sub **)((char *)ent + 0x38);
                subSave = sub;
                if ((sub->flag5 & 0x02) != 0) {
                    result = 1;
                    extent = (g_00a68de0.extentBase + (sub->b0 >> 1)) + (sub->b1 >> 1);
                    if (extent <= 0x200) {
                        si = 0;
                        while (si < 16 && g_00a68de0.used[si] != 0)
                            si++;
                        if (si == 16)
                            return;

                        fn_40c460(ent, &out);
                        g_00a68de0.z[si] = self->w2b6 + out.vy;
                        g_00a68de0.pos[si] = out;
                        g_00a68de0.scale[si] = scale;
                        g_00a68de0.f1[si] = 0;
                        g_00a68de0.f2[si] = 0;

                        v = sub->verts;
                        minY = maxY = v[1];
                        minX = maxX = v[0];
                        minZ = maxZ = v[2];
                        count = sub->count;
                        if (count > 1) {
                            vp = v + 4;
                            vpCount = count - 1;
                            do {
                                if (minX > vp[0]) minX = vp[0];
                                if (minY > vp[1]) minY = vp[1];
                                if (minZ > vp[2]) minZ = vp[2];
                                if (maxX < vp[0]) maxX = vp[0];
                                if (maxY < vp[1]) maxY = vp[1];
                                if (maxZ < vp[2]) maxZ = vp[2];
                                vp += 4;
                                vpCount--;
                            } while (vpCount != 0);
                        }
                        minX >>= 2;
                        maxX >>= 2;
                        minY = minX >> 2;
                        maxY = maxX >> 2;
                        minZ = minX >> 2;
                        maxZ = maxX >> 2;
                        vec.vx = (short)((maxX + minX) / 2);
                        vec.vy = (short)((maxY + minY) / 2);
                        vec.vz = (short)((minZ + maxZ) / 2);
                        g_00a60110 = (vec.vx - minX) * (vec.vx - minX)
                                   + (vec.vy - minY) * (vec.vy - minY)
                                   + (vec.vz - minZ) * (vec.vz - minZ);

                        g_00a68de0.d258 = selfSave->d258;
                        g_00a60110 = fn_41ae40(g_00a60110);
                        if ((selfSave->d24c & 0x40000) == 0)
                            g_00a60110 >>= 5;
                        if (subSave->f14 != 0)
                            acc = fn_4170a0(self, subSave, &vec, acc, si, 0);
                        if (subSave->f18 != 0)
                            acc = fn_417400(self, subSave, &vec, acc, si, 0);
                        *flagPtr |= 0x2000;
                    }
                }
            }
        }
        i++;
        slotPtr++;
        flagPtr++;
    }

    return result;
}
