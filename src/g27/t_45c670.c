#include <string.h>
#pragma intrinsic(memset)

typedef struct BmapInfo {
    int depth; int redShift; int redBits; int redMask;
    int blueShift; int blueBits; int blueMask;
    int greenShift; int greenBits; int greenMask;
    int alphaShift; int alphaBits; int alphaMask;
} BmapInfo;

typedef struct Obj { void *p0; int f4; int f8; int fc; int f10; int f14; int f18; int f1c; int f20; int f24; } Obj;
typedef struct SubObj { char pad[0x18]; void *field18; char pad2[0x10]; int field2C; } SubObj;
typedef struct Cfg { int f00; int f04; int f08; void *f0c; int f10; int f14; void *f18; int f1c; int f20; int f24; int f28; int f2c; int f30; int f34; } Cfg;

extern int g_004b6ae0;
extern char g_004b99e8[];
extern int g_00a86730;

extern void __fastcall fn_472450(BmapInfo *info, int format);
extern void * __fastcall fn_45ec00(int size);
extern SubObj * __fastcall fn_45d6d0(void *this_, int a2, int a3, void *a4, void *a5);
extern void __fastcall fn_45e1f0(void *a, void *b, int c, int d, int e, int f, int g, int h, int i);

void * __fastcall t_45c670(void *this_, int arg2, void *arg3)
{
    BmapInfo bmap;
    Cfg cfg;
    Obj *obj;
    char *p0c;

    fn_472450(&bmap, arg2);
    memset(&cfg, 0, sizeof(cfg));

    cfg.f04 = 0x145;
    cfg.f10 = g_004b6ae0;
    cfg.f00 = 0x145;
    cfg.f08 = 0x18;
    cfg.f1c = 8;
    cfg.f0c = g_004b99e8;
    cfg.f2c = 2;
    p0c = (char *)this_ + 0x0c;
    cfg.f18 = p0c;

    obj = (Obj *)fn_45ec00(0x28);
    memset(obj, 0, 0x28);

    obj->p0 = fn_45d6d0(this_, cfg.f04, cfg.f08, (void *)bmap.depth, arg3);
    ((SubObj *)obj->p0)->field2C = arg2;

    fn_45e1f0(&cfg, obj->p0, 0, 0, cfg.f04 - 1, cfg.f08 - 1, 0, 0, 0);
    ((SubObj *)obj->p0)->field18 = p0c;
    obj->f8 = 8;
    obj->fc = 8;
    obj->f18 = 0x20;
    obj->f14 = 0x5f;
    obj->f1c = 0x78;
    obj->f10 = 0x28;
    obj->f20 = 0;

    g_00a86730++;
    return obj;
}
