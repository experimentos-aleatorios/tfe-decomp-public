/*
 * probes/r_499470/READABLE.c -- Clean C reconstruction of 0x00499470
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00499470..0x00499635 (TU 101, 453 B code / 464 B span, GAME).
 * - Semantics: process_data_context_main-style loop in jdmainct: copies MCU row
 *   groups from input via pv158->p1 until rowgroup_ctr reaches target, fills
 *   bottom/top context rows via fn_4969e0 and fn_499430, dispatches upsampler/post
 *   via pv15c->p1, and rotates ring buffer pointers mod 3*M.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (464/464 B span, 0 differing bytes, 2 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct Dev {
    int f00;
    int f04;
    int a[10];
    int f30;
    int f34;
    int f38;
    int f3c;
} Dev;

typedef struct Obj Obj;

typedef struct VtA {
    void *p0;
    void (__fastcall *p1)(Obj *th, void *dst, void *src, int off, int n);
} VtA;

typedef struct VtB {
    void *p0;
    void (__fastcall *p1)(Obj *th, void *src, int v38, int arg, int cnt);
} VtB;

struct Obj {
    char pad00[0x18];
    int f18;                /* 0x18 */
    int f1c;                /* 0x1c */
    char pad20[0x14];       /* 0x20..0x33 */
    int f34;                /* 0x34 */
    char pad38[0xac];       /* 0x38..0xe3 */
    int fe4;                /* 0xe4 */
    char padE8[0x64];       /* 0xe8..0x14b */
    Dev *pdev;              /* 0x14c */
    char pad150[8];         /* 0x150..0x157 */
    VtA *pv158;             /* 0x158 */
    VtB *pv15c;             /* 0x15c */
};

extern void __fastcall fn_4969e0(int c, int d, int s0, int s1, int s2, int s3);
extern void __fastcall fn_499430(int c, int d, int s0, int s1);

void __fastcall t_499470(Obj *th, void *base, unsigned int *ps0, unsigned int lim1, int arg, unsigned int *pcnt, unsigned int limc)
{
    Dev *dev = th->pdev;
    int triple = th->fe4 * 3;
    unsigned int cnt;
    int i;

    while (*pcnt < limc) {
        if (*ps0 < lim1) {
            unsigned int rem = lim1 - *ps0;
            cnt = dev->f3c - dev->f34;
            if (cnt >= rem)
                cnt = rem;
            th->pv158->p1(th, (char *)base + (*ps0) * 4, &dev->a[0], dev->f34, cnt);
            if (dev->f30 == th->f1c) {
                for (i = 0; i < th->f34; i++) {
                    int j;
                    for (j = 1; j <= th->fe4; j++) {
                        fn_4969e0(dev->a[i], 0, dev->a[i], -j, 1, th->f18);
                    }
                }
            }
            *ps0 += cnt;
            dev->f34 += cnt;
            dev->f30 -= cnt;
        } else {
            if (dev->f30 != 0)
                return;
            if (dev->f34 < dev->f3c) {
                for (i = 0; i < th->f34; i++)
                    fn_499430(dev->a[i], th->f18, dev->f34, dev->f3c);
                dev->f34 = dev->f3c;
            }
        }
        if (dev->f34 == dev->f3c) {
            th->pv15c->p1(th, &dev->a[0], dev->f38, arg, *pcnt);
            (*pcnt)++;
            dev->f38 += th->fe4;
            if (dev->f38 >= triple)
                dev->f38 = 0;
            if (dev->f34 >= triple)
                dev->f34 = 0;
            dev->f3c = dev->f34 + th->fe4;
        }
    }
}
