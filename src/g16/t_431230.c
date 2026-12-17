/* PORT NOTES:
 * Target: PC.EXE VA 0x00431230..0x004314ff (TU 16 GAME, 713 B code / 720 B span).
 * Signature: int __fastcall t_431230(ValueOwner *owner, unsigned int flag,
 *                                    int fov, int maxDist,
 *                                    ShortVec *vec, ShortVec *out)
 * Semantics: Publishes the view vector, walks the animation table (g_00a2da60[i]
 * indexes g_00a2fa00) and the entity table g_00a312e4[432], filters entities by
 * state flags, and for the nearest entity that exposes a matching animation entry
 * and lies inside two view cones (fn_44bed0) either locks it (writing its position
 * through `out`) or remembers it in the g_00a371xx globals. Returns 1 when locked.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * Verified exact match (0 differing bytes, 26 relocs, lawcheck CLEAN, PLANT OK).
 */

typedef struct AnimInfo {
    unsigned int   flags;       /* +0x00 */
    unsigned char  pad04[5];
    unsigned char  byte09;      /* +0x09 */
    unsigned char  pad0A[0x1A];
} AnimInfo;

typedef struct Target {
    unsigned char  pad00[4];
    int            field04;     /* +0x04 */
    unsigned char  pad08[4];
    short          sx;          /* +0x0C */
    short          sy;          /* +0x0E */
    short          sz;          /* +0x10 */
    unsigned char  pad12[0x24 - 0x12];
    unsigned int   flags24;     /* +0x24 */
    unsigned char  flags28;     /* +0x28 */
    unsigned char  pad29[3];
    unsigned char  flags2C;     /* +0x2C */
    unsigned char  count2D;     /* +0x2D */
    unsigned char  pad2E[4];
    unsigned short entries[1];  /* +0x32 */
} Target;

typedef struct ValueOwner {
    unsigned char pad00[0x200];
    int           field200;     /* +0x200 */
    unsigned char pad204[4];
    int           field208;     /* +0x208 */
} ValueOwner;

typedef struct ShortVec { short x, y, z; } ShortVec;

extern unsigned int   g_004c6498;
extern unsigned short g_00a2da60[];
extern AnimInfo      *g_00a2fa00;
extern int   g_00a2d880, g_00a2d884, g_00a2d888;
extern int   g_00a2d890, g_00a2d894, g_00a2d898;
extern short g_00a2d8a0, g_00a2d8a4, g_00a2d8a8;
extern Target *g_00a312e4[];
extern Target *g_00a371f4;
extern int     g_00a371ec;
extern short   g_00a37214, g_00a3723e;

extern int __fastcall fn_41ad00(ValueOwner *owner);
extern int __fastcall fn_41ae40(int x);
extern int __fastcall fn_41ae90(int dx, int dy);
extern int __fastcall fn_441530(int mode);
extern int __fastcall fn_44bed0(short b, short a, int c, int d);

int __fastcall t_431230(ValueOwner *owner, unsigned int flag, int fov,
                        int maxDist, ShortVec *vec, ShortVec *out)
{
    AnimInfo *ai;
    Target *obj;
    int k;
    unsigned int animIdx;
    unsigned short *ip;
    int i, j;
    int sel, result;
    int dx, dy, dist, hi;
    short cone, ang2;

    result = 0;
    sel = fn_41ad00(owner);

    g_00a2d880 = vec->x;
    g_00a2d884 = vec->y;
    g_00a2d888 = vec->z;

    i = 0;
    if (g_004c6498 > 0) {
        ip = g_00a2da60;
        do {
            animIdx = *ip;
            ai = &g_00a2fa00[animIdx];
            if ((ai->flags & 0x800) && (ai->byte09 & 0x80)) {
                for (k = 0; k < 432; k++) {
                    obj = g_00a312e4[k];
                    if (obj == 0)
                        continue;
                    if (obj->field04 == 0)
                        continue;
                    if (!((flag && (obj->flags24 & 0x40008000)) ||
                          (!flag && (obj->flags24 & 0x8000))))
                        continue;
                    if (!(obj->flags2C & 1))
                        continue;
                    if ((obj->flags2C & 4) && (obj->flags28 & 1))
                        continue;
                    if ((obj->flags2C & 8) && (obj->flags28 & 2))
                        continue;
                    if (obj->flags2C & 0x10)
                        continue;
                    for (j = 0; j < obj->count2D; j++) {
                        if (obj->entries[j] == animIdx) {
                            dx = (owner->field200 >> 8) - obj->sx;
                            dy = (owner->field208 >> 8) - obj->sz;
                            cone = (short)((fn_41ae90(dx, dy) - 0x800) << 4);
                            dist = dx * dx + dy * dy;
                            hi = (fov << 15) / 180;
                            if (fn_44bed0(sel, cone, hi, dist)) {
                                g_00a2d890 = -obj->sx;
                                g_00a2d894 = obj->sy;
                                g_00a2d898 = obj->sz;
                                ang2 = (short)((fn_41ae90(fn_41ae40(dist),
                                                          vec->y - obj->sy) - 0x400) << 4);
                                if (fn_44bed0(0, ang2, 0x16c1, dist)) {
                                    if (dist < maxDist) {
                                        if (fn_441530(0x44)) {
                                            result = 1;
                                            out->x = g_00a2d8a0;
                                            out->y = g_00a2d8a4;
                                            out->z = g_00a2d8a8;
                                        } else {
                                            cone += 0x9c4;
                                            maxDist = dist;
                                            g_00a371f4 = obj;
                                            g_00a371ec = dist;
                                            g_00a3723e = cone;
                                            g_00a37214 = ang2;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            i++;
            ip++;
        } while ((unsigned int)i < g_004c6498);
    }
    return (short)result;
}
