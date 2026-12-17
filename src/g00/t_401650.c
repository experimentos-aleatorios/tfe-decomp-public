/*
 * probes/r_401650/READABLE.c -- Clean C reconstruction of 0x00401650
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00401650..0x0040172d (TU 0, 221 B code / 224 B span).
 * - Semantics: Opens resource `name` via fn_402840; if found, unpacks packet
 *   header from `p + 4` via fn_4584b0 into `dst`, dispatches `q1` (dst+0x04..0x0a)
 *   with `dst.cursor` via fn_457680, and if `dst.flags <= 1` dispatches `q2`
 *   (dst+0x10..0x16) with `dst.ext` via fn_457680. Commits/flushes via
 *   fn_457140(0) and fn_458460(1), loops `count` times calling fn_458470(0)
 *   (breaking early if `flag != 0 && fn_401570() != 0`), then frees `p` via
 *   fn_408fa0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 224/224 B (221 B code + 3 B align), 0 differing bytes,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Dst {
    unsigned int flags;          /* +0x00 */
    short t04;                   /* +0x04 */
    short t06;                   /* +0x06 */
    short t08;                   /* +0x08 */
    short t0a;                   /* +0x0a */
    const unsigned char *cursor; /* +0x0c */
    short t10;                   /* +0x10 */
    short t12;                   /* +0x12 */
    short t14;                   /* +0x14 */
    short t16;                   /* +0x16 */
    const unsigned char *ext;    /* +0x18 */
} Dst;

typedef struct QuadShorts {
    short a;
    short b;
    short c;
    short d;
} QuadShorts;

extern void *__fastcall fn_402840(const char *name);
extern void __fastcall fn_4584b0(const unsigned char *src, Dst *dst);
extern void __fastcall fn_457680(QuadShorts *q, const unsigned char *p);
extern void __fastcall fn_457140(int mode);
extern void __fastcall fn_458460(int value);
extern unsigned char __fastcall fn_401570(void);
extern void *__fastcall fn_458470(void *p);
extern void __fastcall fn_408fa0(void *p);

void __fastcall t_401650(const char *name, int count, short flag)
{
    unsigned char *p;
    Dst dst;
    QuadShorts q1;
    QuadShorts q2;

    p = (unsigned char *)fn_402840(name);
    if (p != 0) {
        fn_4584b0(p + 4, &dst);
        q1.a = dst.t04;
        q1.b = dst.t06;
        q1.c = dst.t08;
        q1.d = dst.t0a;
        q2.a = dst.t10;
        q2.b = dst.t12;
        q2.c = dst.t14;
        q2.d = dst.t16;
        fn_457680(&q1, dst.cursor);
        if (dst.flags <= 1) {
            fn_457680(&q2, dst.ext);
        }
        fn_457140(0);
        fn_458460(1);
        while (count-- != 0) {
            if (flag != 0 && fn_401570() != 0) {
                break;
            }
            fn_458470(0);
        }
        fn_408fa0(p);
    }
}
