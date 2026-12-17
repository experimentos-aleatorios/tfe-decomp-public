/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405ef0 (r_405ef0), GAME / TU 0, 221 B code / 224 B span.
 * - Semantics: Loads resource/image data via fn_405e20(path). If non-null, parses
 *   its packet header (obj + 4) via fn_4584b0 into a Dst struct, copies two 4-short
 *   rectangles (rc1, rc2), renders rc1 with dst.cursor via fn_457680, and if
 *   dst.flags <= 1 renders rc2 with dst.ext via fn_457680. Then commits via
 *   fn_457140(0), sets palette/fade mode fn_458460(1), loops `count` times calling
 *   fn_458470(0) (breaking early if `allow_skip` is non-zero and fn_406650() is
 *   non-zero), and frees `obj` via fn_408fa0(obj).
 * - Inputs: path (const char *), count (int), allow_skip (unsigned short).
 * - Callees: fn_405e20, fn_406650, fn_408fa0, fn_457140, fn_457680, fn_458460,
 *   fn_458470, fn_4584b0.
 * - Verification: 224/224 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Dst {
    unsigned int flags;
    short t04;
    short t06;
    short t08;
    short t0a;
    const unsigned char *cursor;
    short t10;
    short t12;
    short t14;
    short t16;
    const unsigned char *ext;
} Dst;

typedef struct Rect {
    short x;
    short y;
    short w;
    short h;
} Rect;

extern unsigned char *__fastcall fn_405e20(const char *path);
extern int __fastcall fn_406650(void);
extern void __fastcall fn_408fa0(void *p);
extern void __fastcall fn_457140(int mode);
extern void __fastcall fn_457680(Rect *rc, const unsigned char *data);
extern void __fastcall fn_458460(int value);
extern void *__fastcall fn_458470(void *p);
extern void __fastcall fn_4584b0(const unsigned char *src, Dst *dst);

void __fastcall t_405ef0(const char *path, int count, unsigned short allow_skip)
{
    unsigned char *obj;
    Dst dst;
    Rect rc2;
    Rect rc1;

    obj = fn_405e20(path);
    if (obj != 0) {
        fn_4584b0(obj + 4, &dst);
        rc1.x = dst.t04;
        rc1.y = dst.t06;
        rc1.w = dst.t08;
        rc1.h = dst.t0a;
        rc2.x = dst.t10;
        rc2.y = dst.t12;
        rc2.w = dst.t14;
        rc2.h = dst.t16;
        fn_457680(&rc1, dst.cursor);
        if (dst.flags <= 1) {
            fn_457680(&rc2, dst.ext);
        }
        fn_457140(0);
        fn_458460(1);
        while (count--) {
            if (allow_skip && fn_406650()) {
                break;
            }
            fn_458470(0);
        }
        fn_408fa0(obj);
    }
}
