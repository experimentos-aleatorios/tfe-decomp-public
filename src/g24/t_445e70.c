/*
 * PORT NOTES:
 * - Target: PC.EXE 0x00445e70 (TU 24, GAME), __fastcall with ret 0x4.
 * - Latches a 3x3 short matrix plus a 3-int translation from the source
 *   block, projects vertex triples and writes three 8-byte vertices per
 *   group, then handles the leftover vertices.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 /nologo /Gr /O2 /c.
 */
typedef struct SVec { short x, y, z, pad; } SVec;
typedef struct Vtx { short x, y, z, pad; } Vtx;
typedef struct Vec3s { short x, pad0, y, pad1, z, pad2; } Vec3s;
typedef struct Mat3x3s { short m[9]; } Mat3x3s;
typedef struct Ctx { int f0; unsigned char f4; unsigned char pad[3]; SVec *f8; } Ctx;

extern SVec g_00546b60, g_00546b68, g_00546b70;
extern SVec g_00546b96[4];
extern int  g_00546bb8;
extern Mat3x3s g_00546bd8;
extern int g_00546c38, g_00546c3c, g_00546c40;
extern int g_005d9418, g_005d941c, g_005d9420;
extern unsigned char g_00a2f980[128];

extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_425b80(void *p);
extern void __fastcall fn_425bb0(short *v, short *mid, short *out);
extern void __fastcall fn_45ef80(int *p, SVec *out, float scale);

void __fastcall t_445e70(Ctx *ctx, unsigned char *src, Vtx *out)
{
    SVec *v;
    SVec *q;
    short *s;
    short *d;
    short *os;
    int i, j;
    int n;
    int groups;
    int total;
    int cnt;
    int rem;

    v = ctx->f8;
    s = (short *)(src + 0x18);
    d = (short *)&g_00546bd8;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            d[i * 3 + j] = s[i * 3 + j];

    g_00546c38 = *(int *)(s + 10);
    g_00546c3c = *(int *)(s + 12);
    g_00546c40 = *(int *)(s + 14);
    g_00546c38 = *(int *)(s + 10);
    g_00546c3c = *(int *)(s + 12);
    g_00546c40 = *(int *)(s + 14);

    n = g_00a2f980[ctx->f4];
    total = 0;
    if (n > 0) {
        q = v + 2;
        os = &out[2].y;
        groups = (unsigned)(n + 2) / 3;
        cnt = groups;
        total = groups * 3;
        do {
            g_00546b60 = v[0];
            g_00546b68 = q[-1];
            g_00546b70 = q[0];

            fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b60, &g_005d9418);
            fn_425b80(&g_005d9418);
            g_00546b96[3].x = (short)g_005d9420;
            fn_45ef80(&g_005d9418, &g_00546b96[0], 1.0f);

            fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b70, &g_005d9418);
            fn_425b80(&g_005d9418);
            g_00546b96[3].z = (short)g_005d9420;
            fn_45ef80(&g_005d9418, &g_00546b96[2], 1.0f);

            fn_425bb0((short *)&g_00546b68, (short *)&g_00546b96[1], &g_00546b96[3].y);

            g_00546bb8 = g_005d9420 / 4;

            out[0].x = g_00546b96[0].x;
            os[-8] = g_00546b96[0].y;
            os[-5] = g_00546b96[1].x;
            os[-4] = g_00546b96[1].y;
            os[-1] = g_00546b96[2].x;
            os[0] = g_00546b96[2].y;
            { int ty = g_00546b96[3].y >> 2;
              int tz = g_00546b96[3].z;
              short tx = g_00546b96[3].x >> 2;
              os[-3] = ty; os[-7] = tx; os[1] = tz >> 2; }

            v += 3;
            q += 3;
            out += 3;
            os += 12;
            cnt--;
        } while (cnt != 0);
    }

    if (total < (int)ctx->f4) {
        rem = ctx->f4 - total;
        do {
            g_00546b60 = v[0];
            fn_40bd90(&g_00546bd8, (Vec3s *)&g_00546b60, &g_005d9418);
            g_005d9418 += g_00546c38;
            g_005d941c += g_00546c3c;
            g_005d9420 += g_00546c40;
            g_00546b96[3].x = (short)g_005d9420;
            fn_45ef80(&g_005d9418, &g_00546b96[0], 1.0f);
            out[0].x = g_00546b96[0].x;
            v++;
            out[0].y = g_00546b96[0].y;
            g_00546bb8 = g_00546b96[3].x / 4;
            out[0].z = (short)g_00546bb8;
            out++;
            rem--;
        } while (rem != 0);
    }
}
