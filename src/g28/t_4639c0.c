/*
 * PORT NOTES:
 * TARGET: PC.EXE VA 0x004639c0..0x00463ea0 (1233 B code / 1248 B span), TU 28.
 * Three consecutive functions: t_4639c0, t_463a00, t_463a60.
 * EXTRA_FLAGS: /nologo /Gr /Og /Oi /Ot /Oy /Ob1 /Gs /Gf /c
 */
#include <stdio.h>

typedef struct CaptureVtbl {
    void *q[24];
    int (__stdcall *m60)(void *self);
    void *m64;
    void *m68;
    int (__stdcall *Restore)(void *self);
} CaptureVtbl;
typedef struct CaptureObj { CaptureVtbl *vtbl; } CaptureObj;

typedef struct Obj45d840 { unsigned char pad0[0x2c]; unsigned int field_2c; } Obj45d840;
typedef struct Surface { unsigned char pad0[0x2c]; int field_2c; } Surface;
typedef struct Obj466360 { char pad0[0x5b4]; int w; int h; } Obj466360;
typedef struct SceneObj { int field_00; int field_04; int field_08; } SceneObj;
typedef struct GlyphFont { char pad0[0x30c]; void *font; } GlyphFont;
typedef struct CaptureState { Surface *surface; unsigned char pad[0x308]; void *font; } CaptureState;

extern CaptureObj *g_005e9dcc;
extern int g_005ea370;
extern int g_005ea384;
extern int g_005ea37c;
extern int g_00a866d4;
extern int g_005ea36c;
extern int g_005ea368;
extern Obj45d840 *g_005e8ee8[];
extern SceneObj *g_005e9c98;
extern CaptureState *g_005e96e8;
extern unsigned char g_00a86160[];
extern int g_004b5c78;
extern int g_004b5c7c;
extern char g_004b7400[];
extern char g_004b7504[];
extern char g_004b7520[];
extern char g_004b7530[];
extern char g_004b7538[];
extern char g_004b7548[];
extern char g_004b7558[];
extern char g_004b7578[];
extern char g_004b7584[];

extern int __fastcall fn_4582c0(void);
extern int __fastcall fn_4582e0(int ecx);
extern int __fastcall fn_45af10(void *arg);
extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern int __fastcall fn_45c310(const char *s);
extern void __fastcall fn_45c4d0(void *font, void *second, char *text, int x, int y, int z);
extern void *__fastcall fn_45d6d0(void *a, int b, int c, int d, int e);
extern void __fastcall fn_45d840(Obj45d840 *obj);
extern void __fastcall fn_45e1f0(void *a, void *b, int c, int d, int e, int f, int g, int h, int i);
extern void __fastcall fn_45e870(int ecx);
extern void __fastcall fn_45ffa0(void);
extern int __fastcall fn_461430(void);
extern int __fastcall fn_461450(void);
extern int __fastcall fn_466360(void *self, int arg);
extern void __fastcall fn_466560(void);
extern void __fastcall fn_466dd0(void);
extern void __fastcall fn_46b280(void);
extern void __fastcall fn_46c6b0(void);
extern void __fastcall fn_46f150(void *a, void *b, int c, int d);
extern void __fastcall fn_479300(void *obj, const char *name, int quality);

int __fastcall t_4639c0(void)
{
    CaptureObj *obj = g_005e9dcc;
    if (obj != 0) {
        int hr = obj->vtbl->m60(obj);
        if (hr == 0x887601c2) {
            obj = g_005e9dcc;
            hr = obj->vtbl->Restore(obj);
            if (hr != 0) {
                fn_45b2b0(0, g_004b7504);
            }
        }
    }
    g_005ea370 = 1;
    return 1;
}

int __fastcall t_463a00(void)
{
    fn_466560();
    if (g_005ea370 != 0) {
        fn_461450();
        g_005ea370 = 0;
    } else {
        if (g_00a866d4 == 0) {
            if (fn_4582e0(0x44) != 0) {
                fn_461450();
            }
        }
    }
    fn_45ffa0();
    fn_466360(&g_005e96e8, 1);
    g_005ea384++;
    return 1;
}

int __fastcall t_463a60(void)
{
    char buf[0x80];
    char name[0x100];
    char path[0x100];
    int i;
    Obj45d840 **pobj;
    Obj45d840 *img;
    char ch;
    int idx;
    SceneObj *sc;

    g_005ea37c++;
    fn_466dd0();
    fn_466560();

    if (g_00a866d4 != 0) {
        goto done;
    }

    if (fn_4582e0(0x76) != 0) {
        if (g_005ea36c > 0) {
            i = 0;
            while (i < g_005ea36c) {
                pobj = g_005e8ee8 + i;
                fn_45d840(*pobj);
                *pobj = 0;
                i++;
            }
        }
        g_005ea36c = 0;
        g_005ea368 = 1;
    }

    if (fn_4582e0(0x77) != 0) {
        if (g_005ea36c > 0) {
            i = 0;
            while (i < g_005ea36c) {
                pobj = g_005e8ee8 + i;
                sc = g_005e9c98;
                fn_45e1f0(*pobj, sc, 0, 0, sc->field_04 - 1, sc->field_08 - 1, 0, 0, 0);
                sprintf(buf, g_004b7584, i, g_005ea36c);
                fn_45c4d0(g_005e96e8->font, g_005e9c98, buf, 5, 5, 0);
                sc = g_005e9c98;
                fn_45e1f0(sc, g_005e96e8->surface, 0, 0, sc->field_04 - 1, sc->field_08 - 1, 0, 0, 0);
                fn_45e870(0x23);
                i++;
            }
        }
        g_005ea368 = 0;
    }

    if (fn_4582e0(0x73) != 0) {
        if (g_005ea36c > 0) {
            ch = 0;
            idx = 0;
            while (ch != 0x0d && ch != 0x1b) {
                ch = (char)fn_4582c0();
                if ((ch >= 'a' && ch <= 'z') ||
                    (ch >= 'A' && ch <= 'Z') ||
                    (ch >= '0' && ch <= '9')) {
                    name[idx] = (char)ch;
                    name[idx + 1] = 0;
                    idx++;
                }
                if (idx != 0) {
                    sprintf(buf, g_004b7578, name);
                    fn_45c4d0(g_005e96e8->font, g_005e96e8->surface, buf, 5, 5, 0);
                }
            }
            if (ch == 0x0d) {
                if (idx != 0) {
                    if (fn_45c310(g_004b7400) == 0) {
                        fn_45b2b0(0, g_004b7558);
                    }
                    img = fn_45d6d0(g_00a86160, g_004b5c78, g_004b5c7c, 0x18, 8);
                    img->field_2c = 0x800;
                    i = 0;
                    while (i < g_005ea36c) {
                        pobj = g_005e8ee8 + i;
                        sprintf(path, g_004b7548, g_004b7400, name, i);
                        fn_45e1f0(*pobj, img, 0, 0, g_004b5c78, g_004b5c7c, 0, 0, 0);
                        fn_479300(img, path, 0x5a);
                        sprintf(buf, g_004b7538, i, g_005ea36c);
                        fn_45c4d0(g_005e96e8->font, g_005e96e8->surface, buf, 5, 5, 0);
                        i++;
                    }
                    fn_45d840(img);
                    fn_46b280();
                }
            }
        }
    }

    if (g_005ea368 != 0 && g_005ea36c < 0x100) {
        img = fn_45d6d0(g_00a86160, g_004b5c78, g_004b5c7c, 0x10, 8);
        g_005e8ee8[g_005ea36c] = img;
        img->field_2c = g_005e96e8->surface->field_2c;
        fn_45e1f0(g_005e9c98, g_005e8ee8[g_005ea36c], 0, 0, g_004b5c78, g_004b5c7c, 0, 0, 0);
        sprintf(buf, g_004b7530, g_005ea36c);
        fn_45c4d0(g_005e96e8->font, g_005e9c98, buf, 5, 5, 0);
        g_005ea36c++;
    }

    if (fn_4582e0(0x2c) != 0) {
        i = 0;
        while (1) {
            sprintf(name, g_004b7520, i);
            if (fn_45af10(name) == 0) break;
            i++;
        }
        fn_46f150(name, g_005e9c98, 0, 0);
        fn_46b280();
        while (fn_4582e0(0x2c) != 0) {
            fn_46c6b0();
        }
    }
done:
    fn_461430();
    return 1;
}
