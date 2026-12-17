/* cand */
#include <math.h>

typedef struct Obj45d890 { unsigned char pad00[0x24]; long field_24; } Obj45d890;
typedef struct SurfaceObj { Obj45d890 *device; unsigned char pad[0x59c]; int field_5a0; } SurfaceObj;
typedef struct ThisObj { SurfaceObj *surface; char embed4[0x5ac]; void *result5b0; int dimW; int dimH; char field5bc[0x10]; int flag5cc; char pad5d0[0x10]; void *field5e0; } ThisObj;
typedef struct Obj466250 { void *field_0; char pad4[0x5AC]; void *field_5b0; } Obj466250;
typedef struct DispMode { int pad00; int width; int height; } DispMode;

extern const float g_004aa390; extern const float g_004aa394; extern const float g_004aa398;
extern const double g_004aa3a0; extern const double g_004aa3a8; extern const float g_004b7500;
extern int g_004b5c68,g_004b5c6c,g_004b5c70,g_004b5c74,g_004b5c78,g_004b5c7c,g_004b5c88;
extern float g_004b7cd4; extern int g_00510584;
extern int g_005e92e8[256];
extern ThisObj g_005e96e8;
extern void *g_005e9c98;
extern DispMode g_005e9df4[]; extern int g_005e9eb8; extern int g_005ea328[]; extern int g_005ea374; extern int g_005ea378;

extern void __fastcall fn_45d890(Obj45d890 *this, long value);
extern int __fastcall fn_4660c0(ThisObj *self, int arg2, int arg3, int arg4);
extern int __fastcall fn_466250(Obj466250 *self, void *arg);
extern void fn_4639c0(void);

int __fastcall t_463810(unsigned int w, int h, int arg)
{
    int saved;
    int idx;
    __int64 qw;
    int i;
    int *p;

    saved = g_005ea378;
    idx = -1;
    qw = w;
    g_004b5c68 = (int)w;
    g_004b5c6c = h;
    g_004b5c70 = (int)w - 1;
    g_004b5c74 = h - 1;
    g_004b5c78 = (int)w;
    g_004b5c7c = h;
    g_004b5c88 = arg;
    g_004b7cd4 = g_004aa398 - ((float)qw - g_004aa390) * g_004aa394;
    g_00510584 = 0;
    i = 0;
    p = g_005e92e8;
    do {
        *p = (int)(g_004aa3a8 * exp((g_004aa3a0 * (-(double)i)) * (double)g_004b7500));
        p++;
        i++;
    } while ((int)p < (int)&g_005e96e8);

    {
        int count = g_005e9eb8;
        i = 0;
        if (count > 0) {
            DispMode *dm = g_005e9df4;
            do {
                if (idx == -1) {
                    if ((int)w == dm->width && h == dm->height) {
                        idx = i;
                    } else {
                        i++;
                        dm++;
                    }
                } else
                    goto check_saved;
            } while (i < count);
        }
        if (idx != -1) {
check_saved:
            if (saved != 0) {
                if (g_005ea328[i] == 0)
                    saved = 0;
            }
        }
    }

    if (fn_4660c0(&g_005e96e8, (int)w, h, arg) == 0) return 0;
    if (fn_466250((Obj466250 *)&g_005e96e8, (void *)saved) == 0) return 0;

    ((unsigned char *)g_005e9df4)[0] = 0;
    ((unsigned char *)g_005e9df4)[1] = 0;
    ((unsigned char *)g_005e9df4)[2] = 0;

    fn_45d890(g_005e96e8.surface->device, (long)fn_4639c0);
    fn_45d890((Obj45d890 *)g_005e9c98, (long)fn_4639c0);

    g_005e96e8.surface->field_5a0 = 1;
    g_005ea374 = 1;
    return 1;
}
