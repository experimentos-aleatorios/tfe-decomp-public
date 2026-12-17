/*
 * src/g12/t_4231a0.c -- Clean C reconstruction of 0x004231a0 (130 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004231a0..0x00423230 (TU 12, GAME), __fastcall(src, dst, arg3).
 * - Semantics: Binds dst->ptr to g_00a319c0; if non-null, initializes a type-6
 *   effect/particle record from src (s0, s2, s4), arg3, two randomized fields via
 *   fn_418dd0, and a lookup value via fn_44f5c0(dst->ptr->f4).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct GObj { int a0; int f4; } GObj;
typedef struct Src { short s0; short s2; short s4; } Src;
typedef struct Dst {
    short t0; short pad2; short t4; unsigned char pad6[10];
    GObj *ptr; short t14; short t16; short t18; unsigned char pad1a[18];
    short t2c; short t2e; short t30; unsigned char pad32[4];
    short t36; short t38; short pad3a; short t3c; int t40; int t44;
} Dst;

extern GObj *g_00a319c0;
extern int __fastcall fn_418dd0(void);
extern int __fastcall fn_44f5c0(int);

void __fastcall t_4231a0(Src *src, Dst *dst, int arg3)
{
    int v, w;
    dst->ptr = g_00a319c0;
    if (g_00a319c0 != 0) {
        short t2, t4;
        int a;
        dst->t0 = 6;
        dst->t14 = src->s0;
        t2 = src->s2;
        a = arg3;
        dst->t16 = t2;
        t4 = src->s4;
        dst->t44 = a;
        dst->t18 = t4;
        v = fn_418dd0() & 0x3f;
        dst->t40 = 0;
        v += 0x200;
        dst->t38 = 0;
        dst->t2c = (short)v;
        dst->t2e = (short)v;
        dst->t30 = (short)v;
        w = fn_418dd0() & 1;
        dst->t3c = 3;
        dst->t4 = (short)w;
        dst->t36 = (short)fn_44f5c0(dst->ptr->f4);
    }
}
