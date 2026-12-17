/*
 * probes/r_481bc0/cand.c -- Clean C reconstruction of 0x00481bc0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00481bc0..0x00481c60 (TU 83, GAME).
 * - Semantics: Draws line segments between consecutive points in a Vec2f pointer
 *   array via fn_45dff0, using g_007a09bc as context. Float coords are converted
 *   to int via __ftol. After the loop over count-1 pairs, connects last to first.
 *   Returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Vec2f {
    float x;
    float y;
} Vec2f;

typedef struct Obj45dff0 {
    char pad[0x1c];
    int field_1c;
} Obj45dff0;

extern int g_007a09bc;
extern void __fastcall fn_45dff0(Obj45dff0 *obj, int edx, int a, int b, int c, int d);

int __fastcall t_481bc0(Vec2f **pts, int count)
{
    int i;

    i = count - 1;
    if (i > 0) {
        Vec2f **p = pts;
        do {
            Vec2f *b = p[1];
            Vec2f *a = p[0];
            fn_45dff0((Obj45dff0 *)g_007a09bc,
                      (int)a->x,
                      (int)a->y,
                      (int)b->x,
                      (int)b->y,
                      -1);
            p++;
            i--;
        } while (i != 0);
    }

    {
        Vec2f *b = pts[count - 1];
        Vec2f *a = pts[0];
        fn_45dff0((Obj45dff0 *)g_007a09bc,
                  (int)a->x,
                  (int)a->y,
                  (int)b->x,
                  (int)b->y,
                  -1);
    }
    return 1;
}
