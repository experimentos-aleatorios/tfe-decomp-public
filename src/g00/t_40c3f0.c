/*
 * src/g00/t_40c3f0.c -- Clean C reconstruction of 0x0040c3f0 (107 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040c3f0..0x0040c460 (TU 0, GAME), __fastcall(obj, vec).
 * - Live-in: ecx = Obj40C3F0 *, edx = Vec3I *. Callee-saved esi; frame 0x38.
 * - Semantics: when the object mode field at +0x236 equals 2, build a short
 *   3x3 rotation matrix from the rotation triple at +0x230, clear the matrix
 *   translation vector, transform the input vector (16-bit truncation) and
 *   write the X/Z results back as 32-bit ints. Y is computed but discarded.
 * - Stack map (S = esp after push esi): inVec at S+0x4..S+0xb (x,y,z,pad),
 *   out at S+0xc..S+0x1b (4 ints, last one unused but allocated), and the
 *   32-byte Mat at S+0x1c..S+0x3b: m[3][3] at S+0x1c, pad at S+0x32,
 *   t[0..2] at S+0x30 / S+0x34 / S+0x38.
 * - Call 1: fn_458650(ecx = obj+0x230, edx = &mat) fills the 3x3 matrix.
 * - Call 2: fn_458780(ecx = &mat, edx = inVec, stack = out) yields 3 ints.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern void __fastcall fn_458650(void *rot, void *mat);
extern void __fastcall fn_458780(const short *mat, const short *vec, int *out);

typedef struct Obj40C3F0 {
    unsigned char pad0[0x230];
    short rot[3];
    short mode;
} Obj40C3F0;

typedef struct Vec3I {
    int x;
    int y;
    int z;
} Vec3I;

typedef struct Mat3x3I {
    short m[3][3];
    short pad;
    int t[3];
} Mat3x3I;

void __fastcall t_40c3f0(Obj40C3F0 *obj, Vec3I *vec)
{
    Mat3x3I mat;
    short inVec[4];
    int out[4];

    if (obj->mode != 2) return;

    fn_458650(&obj->rot, &mat);

    mat.t[2] = 0;
    mat.t[1] = 0;
    mat.t[0] = 0;
    inVec[0] = (short)vec->x;
    inVec[1] = (short)vec->y;
    inVec[2] = (short)vec->z;

    fn_458780((const short *)&mat, inVec, out);

    vec->x = out[0];
    vec->z = out[2];
}
