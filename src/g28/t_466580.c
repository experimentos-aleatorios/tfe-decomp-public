/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466580..0x00466890 (GAME / TU 28), 771 B code / 784 B span.
 * - Semantics: __fastcall void t_466580(void). Walks the sorted index array
 *   g_00685618 over the Rec table g_00671618 (stride 0x14). When the (id, flags)
 *   pair changes and indices are buffered, flushes through the D3D2 device vtable
 *   (SetRenderState slot 0x5c, DrawIndexedPrimitive slot 0x78) and resets the
 *   buffered index count. Emits triangle-fan index triples into g_0068d618.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: Extracting repeated D3D2 SetRenderState/DrawIndexedPrimitive flush arms into `static __inline void flush466580(int id, int fl)` matches both loop and tail flushes cleanly with zero `if (0)` dead code.
 */

typedef struct Rec {
    int self;
    int flags;
    int f08;
    int f0c;
    int f10;
} Rec;

typedef struct DevVtbl {
    unsigned char pad0[0x5c];
    void (__stdcall *SetRenderState)(void *self, int id, int value);
    unsigned char pad1[0x78 - 0x60];
    void (__stdcall *DrawIndexedPrimitive)(void *self, int prim, int minIndex,
                                           void *vertices, int numVertices,
                                           unsigned short *indices,
                                           int primCount, int flags);
} DevVtbl;

typedef struct Dev {
    DevVtbl *vtbl;
} Dev;

typedef struct Blk32 {
    unsigned char b[32];
} Blk32;

extern void __fastcall fn_4664c0(void);
extern int g_00510570;
extern int g_005e8edc;
extern Dev *g_005e9cd0;
extern int g_005e9d90;
extern int g_005e9dc0;
extern int g_005e9dc4;
extern int g_005e9dc8;
extern Blk32 g_005f1618[];
extern Rec g_00671618[];
extern int g_00685618[];
extern unsigned short g_0068d618[];
extern int g_0069e258;
extern int g_0069e25c;
extern int g_0069e268;

static __inline void flush466580(int id, int fl)
{
    Dev *dev;
    if (!(fl & 0x3e)) {
        dev = g_005e9cd0;
        dev->vtbl->SetRenderState(dev, 0x15, 2);
        dev = g_005e9cd0;
        dev->vtbl->SetRenderState(dev, 0x13, g_005e9dc0);
        dev = g_005e9cd0;
        dev->vtbl->SetRenderState(dev, 0x14, g_005e9dc4);
    } else {
        if ((fl & 0x14) && g_005e9dc8) {
            dev = g_005e9cd0;
            dev->vtbl->SetRenderState(dev, 0x13, 2);
            dev = g_005e9cd0;
            dev->vtbl->SetRenderState(dev, 0x14, 2);
        } else {
            dev = g_005e9cd0;
            dev->vtbl->SetRenderState(dev, 0x13, g_005e9dc0);
            dev = g_005e9cd0;
            dev->vtbl->SetRenderState(dev, 0x14, g_005e9dc4);
        }
        if (g_005e8edc == 1) {
            dev = g_005e9cd0;
            dev->vtbl->SetRenderState(dev, 0x29, 1);
        }
        dev = g_005e9cd0;
        dev->vtbl->SetRenderState(dev, 0x15, g_005e9d90);
    }
    if (id == -1)
        id = 0;
    dev = g_005e9cd0;
    dev->vtbl->SetRenderState(dev, 1, id);
    dev = g_005e9cd0;
    dev->vtbl->DrawIndexedPrimitive(dev, 4, 3, g_005f1618, g_0069e258,
                                    g_0068d618, g_0069e268, 4);
}

void __fastcall t_466580(void)
{
    int *pIdx;
    int j;
    int prevId;
    int prevFlags;
    int i;
    int f;
    int blk;
    int newId;
    int flags;
    Rec *r;

    prevFlags = 0;
    prevId = 0;
    fn_4664c0();
    g_0069e268 = 0;
    i = 0;
    if (g_0069e25c > i) {
        pIdx = g_00685618;
        do {
            r = &g_00671618[*pIdx];
            newId = r->self;
            f = r->f0c;
            flags = r->flags;
            blk = r->f10;
            if (prevId != newId || prevFlags != flags) {
                if (g_0069e268 > 0) {
                    flush466580(prevId, prevFlags);
                    g_0069e268 = 0;
                }
            }
            prevId = newId;
            prevFlags = flags;
            for (j = 0; j < f - 2; j++) {
                g_0068d618[g_0069e268++] = (unsigned short)blk;
                g_0068d618[g_0069e268++] = (unsigned short)(j + blk + 1);
                g_0068d618[g_0069e268++] = (unsigned short)(j + blk + 2);
                g_00510570++;
            }
            i++;
            pIdx++;
        } while (i < g_0069e25c);
    }

    if (g_0069e268 > 0) {
        flush466580(prevId, prevFlags);
    }
}
