/*
 * probes/r_4616a0/cand.c -- reconstruction of 0x004616a0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004616a0 (TU 27, GAME), __fastcall with four stack args.
 * - Reconstructs palette/surface setup for a 32-slot table.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct DrawDevice {
    unsigned char reserved[0x5e0];
    void *paletteInterface;
} DrawDevice;

typedef struct RenderDevice {
    char pad0[0x5e0];
    void *ddraw;
    int unk5e4;
    const void *srcDesc;
    char pad5ec[8];
    void *head;
    char pad5f8[0xc8];
    int capsFlags;
} RenderDevice;

typedef struct Surface {
    int field_00;
    int width;
    int height;
    int field_0c;
    unsigned int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
} Surface;

typedef struct RgbQuad {
    unsigned char b;
    unsigned char g;
    unsigned char r;
    unsigned char a;
} RgbQuad;

typedef struct Palette256 {
    RgbQuad entry[256];
} Palette256;

typedef struct Entry4615e0 {
    int state;
    int handle;
    unsigned char pad0[0x8000];
    int flag;
    unsigned char pad1[0x8044];
    void *data;
} Entry4615e0;

extern Entry4615e0 *g_005db3f0;
extern int g_005e8ed8;
extern unsigned char g_005e96e8[];
extern int g_005e9da0;

extern void * __fastcall fn_4659f0(DrawDevice *dev, int mode, void *data);
extern int __fastcall fn_465a60(void *a, void *b, void *c);
extern int __fastcall fn_465ab0(RenderDevice *self, Surface *src);
extern void __fastcall fn_4614a0(Entry4615e0 *slot);
extern void __fastcall fn_4614c0(int idx);
extern void __fastcall fn_461540(int idx);
extern void __fastcall fn_461810(int p0, int p1, int p2, int p3, Entry4615e0 *slot, int one);

int __fastcall t_4616a0(int id, unsigned int idx, int p0, int p1, int p2, int p3)
{
    Palette256 pal;
    unsigned int n;
    void *surface;
    int i;

    n = idx & 0x1fu;
    if (g_005db3f0[n].state == 0) {
        g_005db3f0[n].state = id;
        g_005db3f0[n].flag = 0;
        for (i = 0; i < 16; i++) {
            pal.entry[i].r = (unsigned char)(i * 16);
            pal.entry[i].g = (unsigned char)(i * 16);
            pal.entry[i].b = (unsigned char)(i * 16);
            pal.entry[i].a = 0;
        }
        surface = fn_4659f0((DrawDevice *)g_005e96e8, g_005e9da0, &pal);
        fn_465a60(g_005e96e8, (void *)id, surface);
        g_005db3f0[n].data = surface;
        {
            int handle = fn_465ab0((RenderDevice *)g_005e96e8, (Surface *)id);
            g_005e8ed8++;
            g_005db3f0[n].handle = handle;
        }
        return 1;
    }

    if (p2 == 0x100 && p3 == 0x100) {
        fn_4614c0((int)n);
        fn_461540((int)n);
        g_005db3f0[n].flag = 0;
        fn_4614a0(&g_005db3f0[n]);
        return 1;
    }

    fn_461540((int)n);
    g_005db3f0[n].flag = 1;
    fn_461810(p0, p1, p2, p3, &g_005db3f0[n], 1);
    return 1;
}
