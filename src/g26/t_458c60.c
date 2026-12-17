/*
 * src/g26/t_458c60.c -- Clean C reconstruction of 0x00458c60
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458c60..0x00458de0 (384 B span, TU 26, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

/*
 * probes/r_458c60/cand.c -- reconstruction of 0x00458c60
 */

typedef struct Mat3x3s {
    short m00, m01, m02;
    short m10, m11, m12;
    short m20, m21, m22;
} Mat3x3s;

typedef struct Vec3s {
    short x;
    short pad0;
    short y;
    short pad1;
    short z;
    short pad2;
} Vec3s;

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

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

extern Mat3x3s g_546bd8;
extern SVector g_546b60;
extern SVector g_546b68;
extern SVector g_546b70;
extern SVector g_546b96[4];
extern int g_546bb8;
extern int g_546bbc;
extern int g_546c48;
extern S g_5d9418;

extern void __fastcall fn_40bd90(Mat3x3s *m, Vec3s *v, int *out);
extern void __fastcall fn_425b80(S *p);
extern void __fastcall fn_425bb0(SVector *a, SVector *b, short *out);
extern void __fastcall fn_45ef80(S *p, SVector *v, float s);
extern void __fastcall fn_45f2c0(void);

int __fastcall t_458c60(SVector *p1, SVector *p2, SVector *p3, SVector *o1, SVector *o2,
                        SVector *o3, int unused7, int *avgOut, int *flagOut)
{
    int sum;
    int ret;

    g_546b60 = *p1;
    g_546b68 = *p2;
    g_546b70 = *p3;

    fn_40bd90(&g_546bd8, (Vec3s *)&g_546b60, (int *)&g_5d9418);
    fn_425b80(&g_5d9418);
    g_546b96[3].vx = g_5d9418.f8.w;
    fn_45ef80(&g_5d9418, &g_546b96[0], 1.0f);

    fn_40bd90(&g_546bd8, (Vec3s *)&g_546b70, (int *)&g_5d9418);
    fn_425b80(&g_5d9418);
    g_546b96[3].vz = g_5d9418.f8.w;
    fn_45ef80(&g_5d9418, &g_546b96[2], 1.0f);

    fn_425bb0(&g_546b68, &g_546b96[1], &g_546b96[3].vy);

    g_546bb8 = g_5d9418.f8.i / 4;
    fn_45f2c0();

    sum = g_546b96[3].vx + g_546b96[3].vy + g_546b96[3].vz;
    g_546bb8 = sum / 3 / 4;
    *avgOut = g_546bb8;

    ret = g_546bbc;

    o1->vx = g_546b96[0].vx;
    o1->vy = g_546b96[0].vy;
    o2->vx = g_546b96[1].vx;
    o2->vy = g_546b96[1].vy;
    o3->vx = g_546b96[2].vx;
    o3->vy = g_546b96[2].vy;

    *flagOut = g_546c48;
    return ret;
}
