/*
 * probes/r_4701f0/cand.c -- Reconstruction of 0x004701f0
 */

#include <string.h>
#pragma intrinsic(memcpy, strlen)

typedef struct Surf {
    int stride;
    unsigned char pad04[8];
    unsigned char *pixels;
    unsigned char pad10[0x1c];
    int field_2c;
} Surf;

extern unsigned char g_00a86160[];
extern int g_00a8646c;
extern const char g_004b8cbc[];

extern Surf *__fastcall fn_45d6d0(void *ctx, int w, int h, int bpp, int a5);
extern void __fastcall fn_45c4d0(void *dev, Surf *surf, char *text, int x, int a5, int a6);
extern void __fastcall fn_45e770(Surf *surf);
extern int __stdcall fn_47e3d0(int a1, int a2, int a3, int a4, int a5, int *info);
extern void __cdecl fn_45b2b0(int a1, const char *msg);
extern int __stdcall fn_47e3b0(int a1, int a2);
extern void __fastcall fn_45e7e0(Surf *surf);
extern void __fastcall fn_45d840(Surf *surf);

int __fastcall t_4701f0(char *text, int srcOff, int y)
{
    Surf *surf;
    int info[5];
    char *saved;

    saved = text;
    surf = fn_45d6d0(g_00a86160, 0x280, 0x14, 0x10, 8);
    surf->field_2c = 0x10;
    fn_45c4d0((void *)g_00a8646c, surf, text, 0, 0, 0);
    fn_45e770(surf);

    info[0] = 0x14;
    if (fn_47e3d0(1, 1, 0, 0, 0, info) == 0) {
        fn_45b2b0(0, g_004b8cbc);
    }

    {
        unsigned char *dst;
        unsigned char *src;
        int t;

        t = info[2] * y;
        src = surf->pixels;
        dst = (unsigned char *)(info[1] + t + srcOff * 2);
        y = 10;
        do {
            int len;
            len = (int)strlen(saved);
            memcpy(dst, src, len * 16);
            src += surf->stride;
            dst += info[2];
            y--;
        } while (y != 0);
    }

    fn_47e3b0(1, 1);
    fn_45e7e0(surf);
    fn_45d840(surf);
    return 1;
}
