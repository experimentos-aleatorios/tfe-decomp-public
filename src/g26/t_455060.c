/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00455060..0x00456d70 (TU 26, 7433 B code / 7440 B span).
 * __fastcall: ECX = primitive descriptor, EDX = opaque callback argument.
 * The descriptor holds a sequence of 4-byte slots (+8, +0xc, +0x10, +0x14,
 * +0x18, +0x20, +0x2c).  Each slot is either an obfuscated handle of a cached
 * prim inside the vertex pool, or a raw (short x, short y) coordinate pair.
 * handle ^ 0xa5a5a5a5 inside [g_00546c50, g_005d9410] means "already cached".
 * The vertex pool g_00546c50 holds 15000 prims of 0x28 bytes; g_005d9410 is
 * the running cursor stored right past the end of the pool.
 * Descriptor type byte +7 selects the emission path; the switch arms are
 * ordered like the original binary blocks (grouped by emission shape).
 * x87: the short coordinates are widened to int, converted with fild and
 * scaled by the 2.0f globals (x by g_004b5c8c, y by g_004b5c90).
 * EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

typedef struct Prim {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    char  pad18[8];
    int   f20;
    char  pad24[4];
} Prim;

typedef struct Coord {
    short x;
    short y;
} Coord;

typedef union Ref {
    unsigned int handle;
    Coord pos;
} Ref;

typedef struct Desc {
    char          pad00[7];
    unsigned char type07;
    Ref           r08;
    Ref           r0c;
    Ref           r10;
    Ref           r14;
    Ref           r18;
    Ref           r1c;
    Ref           r20;
    Ref           r24;
    Ref           r28;
    Ref           r2c;
    char          pad30[0xd0];
} Desc;

typedef struct GfxObj {
    char pad00[0x138];
    void (__fastcall *fn138)(Desc *self);
    void (__fastcall *fn13c)(Desc *self, int count, int arg);
    void (__fastcall *fn140)(Desc *self, int count, int arg);
    void (__fastcall *fn144)(Desc *self, int count, int arg);
    void (__fastcall *fn148)(Desc *self, int count, int arg);
    void (__fastcall *fn14c)(Desc *self, int mode, int x, int y);
} GfxObj;

typedef struct R4578C0Obj {
    unsigned char pad0[0x927c0];
    unsigned int  end; int fn_4578c0(unsigned int value);
} R4578C0Obj;

typedef struct PointBuf {
    unsigned char pad0[0x927c0];
    void         *cursor;
} PointBuf;

typedef struct Obj457840 {
    float f0;
    float f4;
    char pad8[0x18];
    int flags20;
} Obj457840;

extern "C" {
extern Prim     g_00546c50[];
extern Prim    *g_005d9410;

extern float        g_004b5c64;
extern int          g_004b5c70;
extern int          g_004b5c74;
extern unsigned int g_004b5c80;
extern unsigned int g_004b5c84;
extern float        g_004b5c8c;
extern float        g_004b5c90;
extern const char   g_004b5ce4[];
extern const char   g_004b5cf8[];
extern unsigned short g_004c68cc;
extern unsigned int g_0051057c;
extern unsigned int g_00510580;
extern GfxObj      *g_005ea754;

extern int __cdecl fn_45b2b0(int a1, const char *a2);
extern int __stdcall fn_4575f0(float x, float y, float w, float h);
extern void __fastcall fn_457840(Obj457840 *self, int unused, int arg1, int arg2);
extern int __fastcall fn_4578c0(R4578C0Obj *obj, void *unused, unsigned int value);
extern int __fastcall fn_4578e0(PointBuf *self, float x, float y, float z);
}

#define HANDLE_MASK 0xa5a5a5a5u
#define POOL_END    ((Prim *)&g_005d9410)

/* Cached prim for a slot, emitted with fn_4575f0. */
#define RECT4575(R) do {                                                    \
    Prim *v; float gval, x, y; unsigned int hv;                             \
    hv = (unsigned int)(R).handle ^ HANDLE_MASK;                             \
    if (hv < (unsigned int)g_00546c50 || hv > (unsigned int)g_005d9410) {    \
        gval = g_004b5c64;                                                  \
        x = (float)(R).pos.x;                                                \
        y = (float)(R).pos.y;                                                \
        y = y * g_004b5c90;                                                  \
        x = x * g_004b5c8c;                                                  \
        if (g_005d9410 >= POOL_END)                                          \
            fn_45b2b0(0, g_004b5cf8);                                        \
        v = g_005d9410; v->f00 = x;                                          \
        v = g_005d9410; v->f04 = y;                                          \
        v = g_005d9410; v->f0c = x;                                          \
        v = g_005d9410; v->f10 = y;                                          \
        v = g_005d9410; v->f14 = 1.0f;                                       \
        if (gval == 0.0f) gval = 1.0f;                                       \
        v = g_005d9410; v->f08 = gval;                                       \
        {                                                                   \
            int h = g_004b5c74;                                             \
            int w = g_004b5c70;                                             \
            v = g_005d9410;                                                 \
            v->f20 = fn_4575f0(v->f00, v->f04, (float)w, (float)h);          \
        }                                                                   \
        hv = (unsigned int)g_005d9410 ^ HANDLE_MASK;                         \
        g_005d9410++; (R).handle = hv;                                       \
    }                                                                       \
} while (0)

/* Cached prim for a slot, emitted with fn_457840. */
#define RECT457840(R) do {                                                  \
    Prim *v; float gval, x, y; unsigned int hv;                             \
    hv = (unsigned int)(R).handle ^ HANDLE_MASK;                             \
    if (hv < (unsigned int)g_00546c50 || hv > (unsigned int)g_005d9410) {    \
        gval = g_004b5c64;                                                  \
        x = (float)(R).pos.x;                                                \
        y = (float)(R).pos.y;                                                \
        y = y * g_004b5c90;                                                  \
        x = x * g_004b5c8c;                                                  \
        if (g_005d9410 >= POOL_END)                                          \
            fn_45b2b0(0, g_004b5cf8);                                        \
        v = g_005d9410; v->f00 = x;                                          \
        v = g_005d9410; v->f04 = y;                                          \
        v = g_005d9410; v->f0c = x;                                          \
        v = g_005d9410; v->f10 = y;                                          \
        v = g_005d9410; v->f14 = 1.0f;                                       \
        if (gval == 0.0f) gval = 1.0f;                                       \
        v = g_005d9410; v->f08 = gval;                                       \
        fn_457840((Obj457840 *)g_005d9410, g_004b5c74, g_004b5c70,          \
                  g_004b5c74);                                              \
        hv = (unsigned int)g_005d9410 ^ HANDLE_MASK;                         \
        g_005d9410++; (R).handle = hv;                                       \
    }                                                                       \
} while (0)

/* Refresh an existing prim for a slot through fn_4578c0 / fn_4578e0. */
#define SPECIAL(R) do {                                                     \
    Prim *v; float gval, x, y; unsigned int hv;                             \
    hv = (unsigned int)(R).handle ^ HANDLE_MASK;                             \
    if (((R4578C0Obj *)g_00546c50)->fn_4578c0(hv) == 0) {                    \
        x = (float)(R).pos.x;                                                \
        y = (float)(R).pos.y;                                                \
        (R).handle = fn_4578e0((PointBuf *)g_00546c50, x * g_004b5c8c, y * g_004b5c90, g_004b5c64); \
    }                                                                       \
} while (0)

extern "C" void __fastcall t_455060(Desc *self, int arg)
{
    switch (self->type07 & ~3) {
    case 0x20:
        RECT4575(self->r08);
        RECT4575(self->r0c);
        RECT4575(self->r10);
        g_005ea754->fn13c(self, 3, arg);
        return;
    case 0x28:
        RECT4575(self->r08);
        RECT4575(self->r0c);
        RECT4575(self->r10);
        RECT4575(self->r14);
        g_005ea754->fn13c(self, 4, arg);
        return;
    case 0x30:
        RECT4575(self->r08);
        RECT4575(self->r10);
        RECT4575(self->r18);
        g_005ea754->fn144(self, 3, arg);
        return;
    case 0x38:
        RECT457840(self->r08);
        RECT457840(self->r10);
        RECT457840(self->r18);
        RECT457840(self->r20);
        g_005ea754->fn144(self, 4, arg);
        return;
    case 0x24:
        RECT457840(self->r08);
        RECT457840(self->r10);
        RECT457840(self->r18);
        g_005ea754->fn140(self, 3, arg);
        return;
    case 0x2c:
        RECT457840(self->r08);
        RECT457840(self->r10);
        RECT457840(self->r18);
        RECT457840(self->r20);
        g_005ea754->fn140(self, 4, arg);
        return;
    case 0x34:
        RECT457840(self->r08);
        SPECIAL(self->r14);
        SPECIAL(self->r20);
        g_005ea754->fn148(self, 3, arg);
        return;
    case 0x3c:
        SPECIAL(self->r08);
        SPECIAL(self->r14);
        SPECIAL(self->r20);
        SPECIAL(self->r2c);
        g_005ea754->fn148(self, 4, arg);
        return;
    case 0x40:
        SPECIAL(self->r08);
        SPECIAL(self->r0c);
        g_005ea754->fn138(self);
        return;
    case 0x48:
        break;
    case 0x4c:
        break;
    case 0x50:
        break;
    case 0x58:
        break;
    case 0x5c:
        break;
    case 0x60:
        break;
    case 0x64:
        g_005ea754->fn14c(self, 1, self->r10.pos.x, self->r10.pos.y);
        return;
    case 0x68:
        break;
    case 0x70:
        break;
    case 0x74:
        g_005ea754->fn14c(self, arg, 8, 8);
        return;
    case 0x78:
        break;
    case 0x7c:
        g_005ea754->fn14c(self, arg, 16, 16);
        return;
    case 0x80:
        g_004c68cc = (unsigned short)(self->r08.handle & 0x1f);
        g_0051057c = (self->r08.handle >> 12) & 0x1e0;
        g_00510580 = (self->r08.handle >> 8) & 0x1e0;
        g_004b5c80 = (self->r08.handle >> 4) & 0x1e0;
        g_004b5c84 = self->r08.handle & 0x1e0;
        break;
    default:
        fn_45b2b0(0, g_004b5ce4);
        break;
    }
}
