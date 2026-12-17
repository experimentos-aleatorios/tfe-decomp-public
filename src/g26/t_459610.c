/* PORT NOTES:
 * - Target: PC.EXE VA 0x00459610..0x00459920 (776 B code / 784 B span, TU 26, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - PS1 PSY-Q GTE RotTransPers4 quad projector: projects four basis vectors
 *   through the single canonical GteRegs block g_00546b00, expands them with
 *   fn_425b80/fn_45ef80, fills OutVert, and submits via fn_454d20.
 *   BREAKTHROUGH: single canonical GteRegs g_00546b00 places v0 at +0x60 (non-zero),
 *   defeating MSVC 5.0 offset-0 store-to-load forwarding cleanly with zero dup-VA aliases.
 */

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct Vec3s {
    short x;
    short pad0;
    short y;
    short pad1;
    short z;
    short pad2;
} Vec3s;

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct S {
    unsigned short f0;
    unsigned char  pad2[4];
    unsigned short f6;
    union {
        int            i;
        unsigned short w;
    } f8;
    unsigned int   fc;
    unsigned char  pad10[12];
    unsigned short f1c;
    unsigned short f1e;
    unsigned short f20;
    unsigned char  pad22[18];
    unsigned short f34;
    unsigned char  pad36[2];
    unsigned short f38;
    unsigned short f3a;
    unsigned short f3c;
    unsigned short f3e;
    unsigned int   f40;
} S;

typedef struct UV {
    short u;
    short v;
} UV;

typedef struct OutVert {
    int  f0;
    unsigned char c4, c5, c6, pad7;
    UV   uv8;
    int  fc;
    unsigned char c10, c11, c12, pad13;
    UV   uv14;
    int  f18;
    unsigned char c1c, c1d, c1e, pad1f;
    UV   uv20;
    unsigned short w24;
    unsigned char pad26[2];
    unsigned char c28, c29, c2a, pad2b;
    UV   uv2c;
    unsigned short w30;
    unsigned char pad32[2];
} OutVert;

typedef struct GteRegs {
    unsigned char pad00[0x60];
    SVector v0;                /* +0x60 -> 0x00546b60 */
    SVector v1;                /* +0x68 -> 0x00546b68 */
    SVector v2;                /* +0x70 -> 0x00546b70 */
    unsigned char pad78[0x1e];
    SVector sxy[4];            /* +0x96 -> 0x00546b96 */
    unsigned char padb6[2];
    int otz;                   /* +0xb8 -> 0x00546bb8 */
    unsigned char padbc[0x1c];
    Mat3x3s rmat;              /* +0xd8 -> 0x00546bd8 */
    unsigned char padea[0x4e];
    int tr_x;                  /* +0x138 -> 0x00546c38 */
    int tr_y;                  /* +0x13c -> 0x00546c3c */
    int tr_z;                  /* +0x140 -> 0x00546c40 */
} GteRegs;

extern GteRegs g_00546b00;
extern S g_005d9418;

extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_425b80(S *p);
extern void __fastcall fn_45ef80(S *p, SVector *v, float s);
extern void __fastcall fn_454d20(void *arg, OutVert *out);

int __fastcall t_459610(SVector *a, SVector *b, SVector *c, SVector *d,
                        unsigned int *e, unsigned int *f, unsigned short *g,
                        unsigned short *h, unsigned char *i, unsigned char *j,
                        unsigned char *k, unsigned char *l, OutVert *out,
                        void *arg12, void *arg13)
{
    UV p1, p2, p3, p4;

    g_00546b00.v0 = *a;
    g_00546b00.v1 = *b;
    g_00546b00.v2 = *c;

    fn_40bd90(&g_00546b00.rmat, (Vec3s *)&g_00546b00.v0, (int *)&g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vx = g_005d9418.f8.w;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[0], 1.0f);

    fn_40bd90(&g_00546b00.rmat, (Vec3s *)&g_00546b00.v2, (int *)&g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vz = g_005d9418.f8.w;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[2], 1.0f);

    fn_40bd90(&g_00546b00.rmat, (Vec3s *)&g_00546b00.v1, (int *)&g_005d9418);
    fn_425b80(&g_005d9418);
    g_00546b00.sxy[3].vy = g_005d9418.f8.w;
    fn_45ef80(&g_005d9418, &g_00546b00.sxy[1], 1.0f);

    g_00546b00.otz = g_005d9418.f8.i / 4;

    p3.u = g_00546b00.sxy[0].vx;
    p3.v = g_00546b00.sxy[0].vy;
    p1.u = g_00546b00.sxy[1].vx;
    p1.v = g_00546b00.sxy[1].vy;
    p2.u = g_00546b00.sxy[2].vx;
    p2.v = g_00546b00.sxy[2].vy;

    *(int *)&g_00546b00.v0 = *(int *)d;
    ((int *)&g_00546b00.v0)[1] = ((int *)d)[1];
    {
        int *work = (int *)&g_005d9418;

        int v[3];

        v[0] = g_00546b00.v0.vx;
        v[1] = g_00546b00.v0.vy;
        v[2] = g_00546b00.v0.vz;

        work[0] = (((int)g_00546b00.rmat.m02 * v[2] +
                    (int)g_00546b00.rmat.m00 * v[0] +
                    (int)g_00546b00.rmat.m01 * v[1]) >> 12);
        work[1] = (((int)g_00546b00.rmat.m12 * v[2] +
                    (int)g_00546b00.rmat.m10 * v[0] +
                    (int)g_00546b00.rmat.m11 * v[1]) >> 12);
        work[2] = (((int)g_00546b00.rmat.m22 * v[2] +
                    (int)g_00546b00.rmat.m20 * v[0] +
                    (int)g_00546b00.rmat.m21 * v[1]) >> 12);
        work[0] += g_00546b00.tr_x;
        work[1] += g_00546b00.tr_y;
        work[2] += g_00546b00.tr_z;
    }
    g_00546b00.sxy[3].vx = g_005d9418.f8.w;

    fn_45ef80(&g_005d9418, &g_00546b00.sxy[0], 1.0f);

    g_00546b00.otz = g_005d9418.f8.i / 4;
    p4.u = g_00546b00.sxy[0].vx;
    p4.v = g_00546b00.sxy[0].vy;

    out->c4 = i[0];
    out->c5 = i[1];
    out->c6 = i[2];
    out->uv8 = p3;
    out->uv14 = p1;
    out->uv20 = p2;
    out->uv2c = p4;
    out->fc = *e;
    out->c10 = j[0];
    out->c11 = j[1];
    out->c12 = j[2];
    out->f18 = *f;
    out->c1c = k[0];
    out->c1d = k[1];
    out->c1e = k[2];
    out->w24 = *g;
    out->c28 = l[0];
    out->c29 = l[1];
    out->c2a = l[2];
    out->w30 = *h;

    fn_454d20(arg12, out);
    return 0;
}
