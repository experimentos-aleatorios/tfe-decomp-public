/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00419150..0x004194c0 (GAME / TU 11), 865 B code / 880 B span.
 * - Semantics: __fastcall(ecx=a, edx=b; stack: c, d, p1, p2, p3). Scans 0x14-stride
 *   record array g_00a5f870 up to sentinel g_00a5d240 for a free slot (flag at +0x12),
 *   populates it, copies the three Vec3s into 0x18-stride g_00a5f860, computes a random
 *   rotated offset using fn_40cff0/fn_40d010, and writes 9 scaled vertices into
 *   0x30-stride g_00a5c810, incrementing g_00a5f650.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: Union `{ int f10; struct { short f10lo, f12; } halves; }` cleanly
 *   models 32-bit `d` store + 16-bit `+0x12` flag; nested `{ int cv, sv; { ... } }`
 *   and `{ short nrnd = ...; }` block scopes match exact MSVC 5.0 live ranges.
 */

typedef struct Vec3s {
    short x, y, z, w;
} Vec3s;

/* 0x14-byte record; the active flag at +0x12 aliases the high half of f10. */
typedef struct Rec419150 {
    unsigned char pad[8];
    short f08, f0a, f0c;
    short pad0e;
    union {
        int f10;
        struct {
            short f10lo, f12;
        } halves;
    } u;
} Rec419150;

typedef struct Geom419150 {
    short v[12];
} Geom419150; /* 0x18 */

typedef struct Vert419150 {
    int v[12];
} Vert419150; /* 0x30 */

extern Rec419150 g_00a5d240[];
extern Rec419150 *g_00a5f870;
extern Vert419150 *g_00a5c810;
extern Geom419150 *g_00a5f860;
extern short g_00a5f648;
extern short g_00a5f64a;
extern int g_00a5f650;

extern int __fastcall fn_418d80(void);
extern int __fastcall fn_40cff0(int x);
extern int __fastcall fn_40d010(int x);

int __fastcall t_419150(int a, int b, int c, int d,
                        Vec3s *p1, Vec3s *p2, Vec3s *p3)
{
    short rot[2][2];
    short cc[3];
    int t0;
    int cosv, sinv;

    if (g_00a5f870 == g_00a5d240)
        return 1;

    while (g_00a5f870->u.halves.f12) {
        g_00a5f870++;
        g_00a5c810++;
        g_00a5f860++;
        if (g_00a5f870 == g_00a5d240)
            return 1;
    }

    cc[0] = (short)((p1->x + p2->x + p3->x) / 3);
    cc[1] = (short)((p1->y + p2->y + p3->y) / 3);
    cc[2] = (short)((p1->z + p2->z + p3->z) / 3);

    g_00a5f870->f08 = (short)a;
    g_00a5f870->f0a = (short)b;
    g_00a5f870->f0c = (short)c;
    g_00a5f870->u.f10 = d;

    g_00a5f860->v[0] = p1->x;
    g_00a5f860->v[1] = p1->y;
    g_00a5f860->v[2] = p1->z;
    g_00a5f860->v[4] = p2->x;
    g_00a5f860->v[5] = p2->y;
    g_00a5f860->v[6] = p2->z;
    g_00a5f860->v[8] = p3->x;
    g_00a5f860->v[9] = p3->y;
    g_00a5f860->v[10] = p3->z;
    g_00a5f860->v[3] = p1->w;
    g_00a5f860->v[7] = p2->w;
    g_00a5f860->v[11] = p3->w;

    g_00a5f870->u.halves.f12 = 1;

    t0 = (fn_418d80() & 0x1fff) - 0x1000;
    {
        int cv = fn_40cff0(t0);
        int sv = fn_40d010(t0);
        {
            cosv = g_00a5f648;
            sinv = g_00a5f64a;
            rot[0][0] = (short)((cv * cosv - sv * sinv) >> 13);
            rot[1][0] = (short)((cv * sinv + sv * cosv) >> 13);
        }
    }

    {
        short nrnd = (short)(-(fn_418d80() & 0x3fff));

        g_00a5c810->v[0] = rot[0][0] - ((int)p1->x << 3) + ((int)cc[0] << 3);
        g_00a5c810->v[1] = nrnd - ((int)p1->y << 3) + ((int)cc[1] << 3);
        g_00a5c810->v[2] = rot[1][0] - ((int)p1->z << 3) + ((int)cc[2] << 3);
        g_00a5c810->v[4] = rot[0][0] - ((int)p2->x << 3) + ((int)cc[0] << 3);
        g_00a5c810->v[5] = nrnd - ((int)p2->y << 3) + ((int)cc[1] << 3);
        g_00a5c810->v[6] = rot[1][0] - ((int)p2->z << 3) + ((int)cc[2] << 3);
        g_00a5c810->v[8] = rot[0][0] - ((int)p3->x << 3) + ((int)cc[0] << 3);
        g_00a5c810->v[9] = nrnd - ((int)p3->y << 3) + ((int)cc[1] << 3);
        g_00a5c810->v[10] = rot[1][0] - ((int)p3->z << 3) + ((int)cc[2] << 3);
    }

    g_00a5f650++;
    return 0;
}
