/*
 * src/g27/t_45f2c0.c -- Clean C reconstruction of PC.EXE 0x0045f2c0 (275 B code / 288 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045f2c0..0x0045f3e0 (TU 27, GAME), 7 relocs, 0 B .rdata
 *   (reuses extern const float g_004aa2fc = 0.0f owned by src/g27/t_45ef80.c).
 * - Checks the 3 vertex handle slots in g_00546b96[0..2] for the 0x7fff sentinel;
 *   if none are sentinel, decodes obfuscated VVert* handles (^ 0xa5a5a5a5), computes
 *   edge vectors u = p0->pos - p1->pos and v = p2->pos - p1->pos, evaluates the signed
 *   volume / backface dot product (v x u) . p0->pos, and stores +1 (> 0.0f) or -1
 *   into g_00546bbc.
 * - BREAKTHROUGH: C2.EXE Pass-17 x87 audit (0x461be4 -> 0x461cb2 -> 0x47aef0 -> 0x462ba7
 *   -> 0x45f3df, Guard Card #37) + c2_pass_xray deltas proved C1.DLL macro parenthesization
 *   (VSUB / CROSS2 / DOT3) emits op=0x138 (FP_PAREN_FENCE), routing memory floats through
 *   sk3 x87 temps so 0x45f3df emits popping fsubp pairs (fsubp=6, fsubm=3) and Pass-34
 *   (0x42e1a4) folds adjacent FSTP+FLD into the two fst [esp+0x14] / fst [esp+0x10] hits.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (288/288 B, differing=0, 7/7 relocs), 0 /W3 warnings,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct SVector {
    short vx;
    short vy;
    short vz;
    short pad;
} SVector;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct VVert {
    float sx;
    float sy;
    float sz;
    Vec3 pos;
} VVert;

extern SVector g_00546b96[4];
extern int g_00546bbc;
extern const float g_004aa2fc;

#define VSUB(a, b) ((a) - (b))
#define CROSS2(a, b, c, d) ((a) * (b) - (c) * (d))
#define DOT3(a, b, c, x, y, z) (((a) * (x) + (b) * (y)) + (c) * (z))

void __fastcall t_45f2c0(void)
{
    VVert *p0, *p1, *p2;
    float ux, uy, uz, vx, vy, vz, d;
    int r;

    if (g_00546b96[0].vx == 0x7fff || g_00546b96[1].vx == 0x7fff || g_00546b96[2].vx == 0x7fff) {
        g_00546bbc = -1;
        return;
    }

    p0 = (VVert *)(*(unsigned int *)&g_00546b96[0] ^ 0xa5a5a5a5u);
    p1 = (VVert *)(*(unsigned int *)&g_00546b96[1] ^ 0xa5a5a5a5u);
    p2 = (VVert *)(*(unsigned int *)&g_00546b96[2] ^ 0xa5a5a5a5u);

    ux = VSUB(p0->pos.x, p1->pos.x);
    uy = VSUB(p0->pos.y, p1->pos.y);
    uz = VSUB(p0->pos.z, p1->pos.z);
    vx = VSUB(p2->pos.x, p1->pos.x);
    vy = VSUB(p2->pos.y, p1->pos.y);
    vz = VSUB(p2->pos.z, p1->pos.z);

    d = DOT3(CROSS2(vx, uy, vy, ux), CROSS2(vz, ux, vx, uz), CROSS2(vy, uz, vz, uy),
             p0->pos.z, p0->pos.y, p0->pos.x);

    if (d > g_004aa2fc) {
        r = 1;
    } else {
        r = -1;
    }
    g_00546bbc = r;
}
