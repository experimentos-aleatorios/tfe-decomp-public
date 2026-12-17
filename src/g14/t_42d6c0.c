#include <windows.h>
#include <string.h>
/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042d6c0..0x0042dd70 (1701 B code / 1712 B span), TU 14.
 * - Calling convention: __fastcall(void), returns 0 on success or 1 on load failure.
 * - Level loader / initialization routine: constructs five data file paths via
 *   fn_42ddd0, loads and checksum-verifies each block (up to 5 retries per file),
 *   copies the static table into g_00a2fac0 via inline memcpy, relocates global
 *   entity/animation tables, and finalizes the level via fn_438790.
 * - Plain local buffers and scalars match PC.EXE's 0x154 stack frame directly
 *   (no synthetic packing structs); Pass-28 packs `expected` with `v14` naturally.
 */
#pragma intrinsic(memcpy)

typedef struct Wrapper { void *ptr; } Wrapper;
typedef struct Container42d650 { void *ptr; } Container42d650;
typedef struct Ctx42D1E0 { void *f00; } Ctx42D1E0;
typedef struct AnimInfo { unsigned char pad[0x1c]; int f1c; int f20; } AnimInfo;
typedef struct Entity24 { void *f00; void *f04; void *f08; unsigned char pad0c[0x18]; unsigned int flags24; } Entity24;
typedef struct Entity248 {
    void *f00;
    void *f04;
    void *f08;
    unsigned char pad0c[0xc];
    void *f18;
    unsigned char pad1c[0x22c];
    unsigned int flags248;
} Entity248;
typedef struct Obj31f90 {
    unsigned char pad00[0x08];
    int f08;
    short f0c;
    short pad0e;
    short f10;
    short pad12;
    short f14;
    short pad16;
    short f18;
    short pad1a;
    short f1c;
    short pad1e;
    short f20;
    short pad22;
    short f24;
    short pad26;
    short f28;
} Obj31f90;
typedef struct Hdr { void *f00; void *f04; void *f08; void *f0c; void *f10; void *f14; void *f18; } Hdr;
typedef struct Slot { unsigned int f00; unsigned int f04; } Slot;

typedef struct Cleanup {
    unsigned int pool0[16];
    unsigned int pool1[16];
    unsigned int pool2[16];
    unsigned int pool3[16];
    unsigned int pool4[16];
    unsigned char cnt0[16];
    unsigned char cnt1[16];
    unsigned char cnt2[16];
    unsigned char cnt3[16];
    unsigned char cnt4[16];
    unsigned int pool5[16];
    unsigned int pool6[16];
    unsigned int pool7[16];
    unsigned int pool8[16];
    unsigned int pool9[16];
    unsigned int pool10[16];
} Cleanup;

extern void __fastcall fn_45a240(void);
extern void __fastcall fn_42ddd0(char *base, char *map5, char *map1, char *map2, char *map3, char *map4);
extern void *__fastcall fn_42d0b0(const char *name, int *outSize);
extern void __fastcall fn_44e4a0(void *self);
extern int __fastcall fn_42d680(unsigned char *base, int count, int end, int expected);
extern void __fastcall fn_42ddb0(int key);
extern void __fastcall fn_44e310(void *self);
extern void __fastcall fn_42eff0(void *self);
extern void __fastcall fn_41b9e0(void);
extern void __fastcall fn_41b960(int a, int b);
extern void __fastcall fn_41ba00(int key);
extern void __fastcall fn_42d150(void *p);
extern void __fastcall fn_42d170(Wrapper *self);
extern void __fastcall fn_42d330(void *self);
extern void __fastcall fn_42d260(void *self);
extern void __fastcall fn_42d510(void **self);
extern void __fastcall fn_42d1e0(Ctx42D1E0 *self);
extern void __fastcall fn_42d650(Container42d650 *c, int count);
extern void __fastcall fn_438790(void);

extern char *g_004b33b4;
extern const char g_004b33a8[];
extern void *g_004c63bc;
extern void *g_004c640c;
extern unsigned char *g_004b5c58;
extern unsigned int g_004c63f0;
extern unsigned int g_00a37d68;
extern short g_004c6558;
extern unsigned char g_004ae6f7[];
extern Obj31f90 *g_00a31f90;
extern int g_00a35f98;
extern int g_00a362a4;
extern int g_00a362d0;
extern void *g_00a36698[];
extern void *g_00a3669c[];
extern void *g_00a366a0[];
extern int g_00a366a4;
extern void *g_00a35f9c[];
extern void *g_00a3601c[];
extern void *g_00a36020[];
extern Wrapper g_00a31bd0[];
extern void *g_00a312e4[];
extern Entity24 *g_00a31a90[];
extern Slot g_00a30c00[];
extern void *g_00a2fac0[];
extern void *g_00a30b5c[];
extern Entity248 *g_00a31194[];
extern int g_00a3123c[];
extern char g_00a30b60[];
extern char g_00a31140[];
extern char g_00a2fb7c[];
extern Cleanup g_00a367fc;
extern void *g_00a2fb4c[];
extern void *g_00a366ac;
extern int g_004c6560;
extern unsigned short g_00a2da56;
extern unsigned short g_00a2da54;
extern unsigned short g_00a2da5c;
extern unsigned short g_00a2da5e;
extern short g_00a36632;
extern AnimInfo *g_00a2fa00;
extern char g_00a2fbe0[];

int __fastcall t_42d6c0(void)
{
    char path24[0x40], path64[0x40], patha4[0x40], pathe4[0x40], path124[0x40];
    int outSize, v14, tries, v1c, v20;
    void *p, *hdr;
    int expected;
    unsigned int i;
    void **pp;
    Entity248 *e;
    AnimInfo *ai;
    Obj31f90 *obj;
    char *pa;
    int *pi;

    fn_45a240();
    fn_42ddd0(g_004b33b4, path124, patha4, pathe4, path64, path24);
    g_004c640c = g_004c63bc;
    tries = 5;

    do {
        p = fn_42d0b0(path24, &outSize);
        if (p != 0) {
            hdr = p;
            if (strncmp((const char *)p, g_004b33a8, 8) != 0) {
                g_004b5c58[7] = 1;
                return 1;
            }
            {
                Hdr *h = (Hdr *)p;
                int sum3 = (int)h->f14;
                int sum2 = (int)h->f10;
                int sum4 = (int)h->f18;
                i = (int)h->f08;
                expected = (int)h->f0c;
                v20 = sum2;
                v1c = sum3;
                v14 = sum4;
            }
            fn_44e4a0(p);
            p = (void *)fn_42d680((unsigned char *)hdr, 0x20, outSize, i);
            if (p != 0) break;
            fn_42ddb0((int)hdr);
        }
        if (--tries == 0) { g_004b5c58[7] = 1; return 1; }
    } while (p == 0);
    fn_42ddb0((int)p);

    i = 5;
    do {
        p = fn_42d0b0(pathe4, &outSize);
        if (p != 0) {
            fn_44e310(p);
            p = (void *)fn_42d680((unsigned char *)p, 0, outSize, expected);
            if (p != 0) break;
            fn_42ddb0(0);
        }
        if (--i == 0) { g_004b5c58[7] = 1; return 1; }
    } while (p == 0);
    fn_42ddb0((int)p);

    i = 5;
    do {
        p = fn_42d0b0(path64, &outSize);
        if (p != 0) {
            p = (void *)fn_42d680((unsigned char *)p, 0, outSize, v20);
            if (p != 0) break;
        }
        if (--i == 0) { g_004b5c58[7] = 1; return 1; }
    } while (p == 0);
    fn_42eff0(p);

    i = 5;
    do {
        p = fn_42d0b0(patha4, &outSize);
        if (p != 0) {
            p = (void *)fn_42d680((unsigned char *)p, 0, outSize, v1c);
            if (p != 0) break;
        }
        if (--i == 0) { g_004b5c58[7] = 1; return 1; }
    } while (p == 0);
    memcpy(g_00a2fac0, p, 0x1db7 * 4);
    fn_42ddb0((int)p);

    i = 5;
    do {
        p = fn_42d0b0(path124, &outSize);
        if (p != 0) {
            p = (void *)fn_42d680((unsigned char *)p, 0, outSize, v14);
            if (p != 0) break;
        }
        if (--i == 0) { g_004b5c58[7] = 1; return 1; }
    } while (p == 0);

    g_004c63f0 = (unsigned int)p;
    g_00a37d68 = (unsigned int)p;
    fn_41b9e0();
    fn_41b960(0, 0);
    fn_41ba00((int)(signed char)g_004ae6f7[(int)(short)g_004c6558 * 8]);
    fn_42d150(&g_00a31f90);
    fn_42d150(&g_00a35f98);
    fn_42d150(&g_00a362a4);
    fn_42d150(&g_00a362d0);
    fn_42d150(g_00a36698);
    fn_42d150(g_00a3669c);
    fn_42d150(g_00a366a0);
    fn_42d150(&g_00a366a4);

    pp = g_00a35f9c;
    do {
        if (*pp != 0) fn_42d150(pp);
        pp++;
    } while (pp < (void **)g_00a3601c);

    pp = (void **)g_00a3601c;
    do {
        if (*pp != 0) {
            fn_42d150(pp);
            e = (Entity248 *)*pp;
            if (e->f18 != 0) fn_42d150(&e->f18);
        }
        pp++;
    } while (pp < (void **)g_00a36020);

    for (i = 0; i < 0xf0; i++) {
        if (g_00a31bd0[i].ptr != 0) fn_42d170(&g_00a31bd0[i]);
    }

    pp = (void **)g_00a312e4;
    do {
        if (*pp != 0) fn_42d330(pp);
        pp++;
    } while (pp < (void **)g_00a31a90);

    {
        Slot *slot = g_00a30c00;

        do {
            for (i = 4; i != 0; i--) {
                if (slot->f00 != 0) fn_42d260(slot);
                slot++;
            }
        } while (slot < (Slot *)g_00a31140);
    }

    if (g_00a2fac0[0] != 0) fn_42d510(g_00a2fac0);
    ((Entity248 *)g_00a2fac0[0])->f08 = 0;
    ((Entity248 *)g_00a2fac0[0])->f04 = 0;
    ((Entity248 *)g_00a2fac0[0])->f00 = 0;

    pp = g_00a2fb4c;
    do {
        for (i = 3; i != 0; i--) {
            if (*pp != 0) fn_42d1e0((Ctx42D1E0 *)pp);
            pp++;
        }
    } while (pp < (void **)g_00a2fb7c);

    pp = g_00a30b5c;
    do {
        if (*pp != 0) fn_42d510(pp);
        pp++;
    } while (pp < (void **)g_00a30c00);

    {
        int *q = g_00a3123c;

        do {
            if (q[-42] != 0) fn_42d150(q - 42);
            if (q[0] != 0) fn_42d150(q);
            q++;
        } while (q < (int *)g_00a312e4);
    }

    pp = g_00a30b5c;
    do {
        if (*pp != 0) {
            ((Entity248 *)*pp)->flags248 &= 0xfffbffffu;
            if (((Entity248 *)*pp)->f00 != 0)
                ((Entity24 *)((Entity248 *)*pp)->f00)->flags24 &= 0xfffffffbu;
            if (((Entity248 *)*pp)->f04 != 0)
                ((Entity24 *)((Entity248 *)*pp)->f04)->flags24 &= 0xfffffffbu;
            if (((Entity248 *)*pp)->f08 != 0)
                ((Entity24 *)((Entity248 *)*pp)->f08)->flags24 &= 0xfffffffbu;
            ((Entity248 *)*pp)->f08 = 0;
            ((Entity248 *)*pp)->f04 = 0;
            ((Entity248 *)*pp)->f00 = 0;
        }
        pp++;
    } while (pp < (void **)g_00a30c00);

    pp = (void **)g_00a312e4;
    do {
        if (*pp != 0) ((Entity24 *)*pp)->flags24 &= 0xfffffffbu;
        pp++;
    } while (pp < (void **)g_00a31a90);

    if (g_00a366ac != 0) fn_42d150(&g_00a366ac);

    g_004c6560 = (int)g_00a2fac0[0];
    obj = g_00a31f90;
    if ((g_004b5c58[0] & 8) == 0) {
        g_00a2da56 = obj->f0c;
        g_00a2da54 = obj->f10;
        g_00a2da5c = obj->f14;
        g_00a2da5e = obj->f18;
    } else {
        g_00a2da56 = obj->f1c;
        g_00a2da54 = obj->f20;
        g_00a2da5c = obj->f24;
        g_00a2da5e = obj->f28;
    }
    ai = (AnimInfo *)g_00a31f90;
    ai = (AnimInfo *)((char *)ai + ((obj->f08 + 0xa7) << 4));
    g_00a2fa00 = ai;
    for (i = 0; i < (unsigned int)g_00a36632; i++) {
        g_00a2fa00[i].f1c += (int)ai;
        g_00a2fa00[i].f20 += (int)ai;
    }
    pa = g_00a2fbe0;
    pi = (int *)pa;
    do {
        pa = (char *)pi;
        if (*(short *)(pa + 0x76) != 0) {
            if (*(int *)pa != 0) fn_42d150((int *)pa);
            if (pi[1] != 0) fn_42d150(pi + 1);
            *(AnimInfo **)(pa - 4) = &g_00a2fa00[*(short *)(pa + 0x74)];
        }
        pa += 0x7c;
        pi = (int *)pa;
    } while (pa < g_00a30b60);
    for (pp = (void **)((char *)obj + 0x40), i = 0x3e; i != 0; i--) {
        if (*pp != 0) fn_42d150(pp);
        pp += 7;
    }
    for (i = 0; i < 16; i++) {
        if (g_00a367fc.pool5[i] != 0) fn_42d150((int *)&g_00a367fc.pool5[i]);
        if (g_00a367fc.pool6[i] != 0) fn_42d150((int *)&g_00a367fc.pool6[i]);
        if (g_00a367fc.pool7[i] != 0) fn_42d150((int *)&g_00a367fc.pool7[i]);
        if (g_00a367fc.pool8[i] != 0) fn_42d150((int *)&g_00a367fc.pool8[i]);
        if (g_00a367fc.pool9[i] != 0) fn_42d150((int *)&g_00a367fc.pool9[i]);
        if (g_00a367fc.pool0[i] != 0) fn_42d650((Container42d650 *)&g_00a367fc.pool0[i], g_00a367fc.cnt0[i]);
        if (g_00a367fc.pool1[i] != 0) fn_42d650((Container42d650 *)&g_00a367fc.pool1[i], g_00a367fc.cnt1[i]);
        if (g_00a367fc.pool2[i] != 0) fn_42d650((Container42d650 *)&g_00a367fc.pool2[i], g_00a367fc.cnt2[i]);
        if (g_00a367fc.pool3[i] != 0) fn_42d650((Container42d650 *)&g_00a367fc.pool3[i], g_00a367fc.cnt3[i]);
        if (g_00a367fc.pool4[i] != 0) fn_42d650((Container42d650 *)&g_00a367fc.pool4[i], g_00a367fc.cnt4[i]);
        if (g_00a367fc.pool10[i] != 0) fn_42d150((int *)&g_00a367fc.pool10[i]);
    }
    fn_438790();
    return 0;
}
