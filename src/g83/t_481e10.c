/*
 * src/g83/t_481e10.c -- Clean C reconstruction of 0x00481e10 (735 B code / 736 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00481e10..0x004820ef (TU 83, GAME).
 * - Semantics: Decodes XOR-obfuscated point pointers from a command descriptor,
 *   copies vertex colors, counts points with z <= 0.5f, optionally clips via
 *   fn_47a310, accumulates point flags, optionally scales UV fields and merges
 *   via fn_47b1d0, then emits a triangle fan as screen-space vertices through
 *   fn_487020. Returns 0 on early-out, 1 on success.
 * - BREAKTHROUGH: In MSVC 5.0 /O2 x87 UV-scaling loops, widening the operands
 *   via `(float)((double)s->f18 * (double)s->f8); s->f1c = (float)((double)s->f1c * (double)s->f8);`
 *   prevents MSVC from folding the first `fld [eax+8]` into `fmul [eax+8]` and
 *   matches the pipelined `fld u; fld k; fld v; fxch st(1); fmulp st(2),st; fmul k`
 *   sequence byte-for-byte.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 736/736 B span, 0 differing bytes, 18 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Pt {
    float x;
    float y;
    float f8;
    unsigned char pad0c[8];
    float f14;
    float f18;
    float f1c;
    int f20;
    unsigned char b24;
    unsigned char b25;
    unsigned char b26;
    unsigned char pad27;
} Pt;

typedef struct Vec2f {
    float x;
    float y;
} Vec2f;

typedef struct Cmd {
    unsigned char pad0[4];
    unsigned char b4;
    unsigned char b5;
    unsigned char b6;
    unsigned char pad7;
    unsigned int p8;
    unsigned char bc;
    unsigned char bd;
    unsigned char be;
    unsigned char padf;
    unsigned int p10;
    unsigned char b14;
    unsigned char b15;
    unsigned char b16;
    unsigned char pad17;
    unsigned int p18;
    unsigned char b1c;
    unsigned char b1d;
    unsigned char b1e;
    unsigned char pad1f;
    unsigned int p20;
} Cmd;

typedef struct ScreenVert {
    int x;
    int y;
    int r;
    int g;
    int b;
} ScreenVert;

typedef int (__stdcall *MergeFn)(int);

extern int g_004b5c70;
extern int g_004b5c74;
extern int g_00510560;
extern int g_007a09bc;
extern void (__cdecl *g_007bce50)(void *);
extern const float g_004aa624;

extern int __stdcall fn_479c50(int x);
extern void __cdecl fn_47ade0(void *p);
extern int __fastcall fn_47a310(MergeFn merge, Pt **pts, int n, float thr);
extern int __fastcall fn_47b1d0(void *param1, void *param2, Pt **arr, int count, Pt **outBuf);
extern int __fastcall fn_481bc0(Vec2f **pts, int count);
extern void __cdecl fn_487020(int ctx, ScreenVert *verts);

int __fastcall t_481e10(Cmd *cmd, int count, int unused)
{
    Pt *pts[220];
    ScreenVert sv[3];
    int flagsOr = 0;
    unsigned int flagsAnd = ~0u;
    int hitCount;
    int n;
    Pt **p;
    Pt *s;
    unsigned char r, g, b;

    if (count < 3)
        return 0;

    pts[0] = (Pt *)(cmd->p8 ^ 0xa5a5a5a5u);
    pts[1] = (Pt *)(cmd->p10 ^ 0xa5a5a5a5u);
    if (count == 3) {
        pts[2] = (Pt *)(cmd->p18 ^ 0xa5a5a5a5u);
    } else {
        pts[3] = (Pt *)(cmd->p18 ^ 0xa5a5a5a5u);
        pts[2] = (Pt *)(cmd->p20 ^ 0xa5a5a5a5u);
    }

    b = cmd->b6;
    g = cmd->b5;
    r = cmd->b4;
    s = pts[0];
    s->b24 = r;
    s->b25 = g;
    s->b26 = b;
    b = cmd->be;
    g = cmd->bd;
    r = cmd->bc;
    s = pts[1];
    s->b24 = r;
    s->b25 = g;
    s->b26 = b;

    if (count == 3) {
        unsigned char t16 = cmd->b16, t15 = cmd->b15;
        s = pts[2];
        s->b24 = cmd->b14;
        s->b25 = t15;
        s->b26 = t16;
    } else {
        {
            unsigned char t1c = cmd->b1c, t1e = cmd->b1e;
            g = cmd->b1d;
            s = pts[2];
            s->b24 = t1c;
            s->b25 = g;
            s->b26 = t1e;
        }
        {
            unsigned char t16 = cmd->b16, t15 = cmd->b15;
            s = pts[3];
            s->b24 = cmd->b14;
            s->b25 = t15;
            s->b26 = t16;
        }
    }

    hitCount = 0;
    if (count > 0) {
        p = &pts[0];
        n = count;
        do {
            if (!((*p)->f14 > g_004aa624))
                hitCount++;
            p++;
        } while (--n);
    }
    if (hitCount == count)
        return 0;

    if (hitCount != 0)
        count = fn_47a310(fn_479c50, pts, count, 0.5f);

    if (count > 0) {
        p = &pts[0];
        n = count;
        do {
            flagsAnd &= (*p)->f20;
            flagsOr |= (*p)->f20;
            p++;
        } while (--n);
    }
    if (flagsAnd != 0)
        return 0;

    if (g_00510560 != 0) {
        fn_481bc0((Vec2f **)pts, count);
        return 0;
    }

    if (flagsOr != 0) {
        if (count > 0) {
            p = &pts[0];
            n = count;
            do {
                s = *p;
                s->f18 = (float)((double)s->f18 * (double)s->f8);
                s->f1c = (float)((double)s->f1c * (double)s->f8);
                p++;
            } while (--n);
        }
        g_007bce50 = fn_47ade0;
        count = fn_47b1d0(g_004b5c70, g_004b5c74, pts, count, &pts[20]);
        if (count < 3)
            return 0;
    }

    n = count - 2;
    if (n > 0) {
        p = &pts[2];
        do {
            s = pts[0];
            sv[0].x = (int)s->x;
            sv[0].y = (int)s->y;
            sv[0].r = s->b24;
            sv[0].g = s->b25;
            sv[0].b = s->b26;
            s = p[-1];
            sv[1].x = (int)s->x;
            sv[1].y = (int)s->y;
            sv[1].r = s->b24;
            sv[1].g = s->b25;
            sv[1].b = s->b26;
            s = p[0];
            sv[2].x = (int)s->x;
            sv[2].y = (int)s->y;
            sv[2].r = s->b24;
            sv[2].g = s->b25;
            sv[2].b = s->b26;
            fn_487020(g_007a09bc, sv);
            p++;
        } while (--n);
    }
    return 1;
}
