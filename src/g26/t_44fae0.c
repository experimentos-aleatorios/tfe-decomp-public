/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044fae0..0x0044fc70 (389 B code / 400 B span, TU 26, GAME).
 * - Semantics: Builds scaled rotation/transform matrices on Xform `self` using
 *   wide/normal scale selection (*g_004b5c58 & 0x20000) and transforms 5 vectors.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct T458630 {
    char pad0[0x14];
    int field14;
    int field18;
    int field1c;
} T458630;

typedef struct Dst458a20 {
    unsigned char pad0[0x14];
    unsigned int f14;
    unsigned int f18;
    unsigned int f1c;
} Dst458a20;

typedef struct Src458a20 {
    unsigned int v0;
    unsigned int v4;
    unsigned int v8;
} Src458a20;

typedef struct Mat {
    short m[3][3];
    short mPad;
    int t[3];
} Mat;

typedef struct SVec {
    short x, y, z, pad;
} SVec;

typedef struct V3 {
    int x, y, z, pad;
} V3;

typedef struct ScaleU {
    int x, y, z, w;
} ScaleU;

typedef struct Xform {
    SVec base;
    SVec ang;
    unsigned char rsv10[0x10];
    Mat rot0;
    Mat rot1;
    Mat rot2;
    V3 out0;
    V3 out1;
    V3 out2;
    SVec in3;
    SVec in4;
    V3 out3;
    V3 out4;
    SVec in5;
    SVec in6;
    unsigned char rsvF0[0x10];
    V3 out5;
} Xform;

extern unsigned int *g_004b5c58;

extern void __fastcall fn_458580(Mat *m);
extern void __fastcall fn_4585e0(Mat *m);
extern void __fastcall fn_458630(T458630 *p);
extern void __fastcall fn_458650(const SVec *rot, Mat *m);
extern void __fastcall fn_458780(const short *mat, const short *vec, int *out);
extern Dst458a20 *__fastcall fn_458a20(Dst458a20 *dst, const Src458a20 *src);
extern void __fastcall fn_458a40(Mat *dst, const Mat *src);
extern void __fastcall fn_458a70(Mat *dst, const ScaleU *scale);

void __fastcall t_44fae0(Xform *self)
{
    SVec rotAng;
    SVec zAng;
    ScaleU scales[2];
    ScaleU *scale;
    Mat tmp;

    scales[0].x = 0x2000;
    scales[0].y = 0x2000;
    scales[0].z = 0x2000;
    scales[1].y = 0x2000;
    scales[0].w = 0;
    scales[1].z = 0x2000;
    scales[1].x = 0x4000;
    scales[1].w = 0;

    scale = &scales[0];
    if (*g_004b5c58 & 0x20000)
        scale = &scales[1];

    fn_458650(&self->ang, &self->rot0);
    fn_458a70(&self->rot0, scale);
    fn_458780((const short *)&self->rot0, (const short *)&self->base,
              (int *)&self->out0);
    fn_458a20((Dst458a20 *)&self->rot0, (const Src458a20 *)&self->out0);

    fn_458650(&self->ang, &self->rot2);
    fn_458a70(&self->rot2, scale);

    fn_4585e0(&self->rot0);
    fn_458630((T458630 *)&self->rot0);
    fn_458580(&self->rot2);
    fn_458a40(&self->rot0, &self->rot1);

    rotAng.y = self->ang.y;
    rotAng.z = 0;
    rotAng.x = 0;
    fn_458650(&rotAng, &tmp);
    fn_458a70(&tmp, scale);
    scale->x >>= 2;
    scale->y >>= 2;
    scale->z >>= 2;
    fn_458a70(&self->rot1, scale);

    zAng.z = (short)0xff00;
    zAng.x = 0;
    zAng.y = 0;
    fn_458780((const short *)&tmp, (const short *)&zAng, (int *)&self->out5);
    fn_458780((const short *)&tmp, (const short *)&self->in3, (int *)&self->out1);
    fn_458780((const short *)&tmp, (const short *)&self->in4, (int *)&self->out2);
    fn_458780((const short *)&tmp, (const short *)&self->in5, (int *)&self->out3);
    fn_458780((const short *)&tmp, (const short *)&self->in6, (int *)&self->out4);
}
