/*
 * src/g26/t_454d20.c -- Clean C reconstruction of 0x00454d20
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454d20..0x00455030 (769 B code / 784 B span, TU 26, GAME).
 * - Semantics: "addprim" — increments global primitive counter g_0051056c,
 *   dispatches on `(p->type & ~3)` across PSX-style primitive types (F3/FT3/F4/
 *   FT4/G3/GT3/G4/GT4, flat/line/sprite/tpage types, or logs
 *   "Bad prim in addprim (%X)" via fn_45b2b0 on default). For polygon prims
 *   whose first vertex handle (`ref8 ^ 0xA5A5A5A5`) lies inside the vertex pool
 *   `[g_00546c50, g_005d9410]`, performs frustum outcode culling by AND-ing the
 *   `clip` masks (+0x20) of all 3 or 4 referenced `VVert`s; if non-zero, returns
 *   early without linking. Otherwise links `p` at the head of `*head`.
 * - Notes: `#include <math.h>` aligns C1 symbol numbering so Pass-2
 *   HASH16_TIEBREAK orders the associative `&` clip chains identically to the
 *   original TU 26 compilation unit.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <math.h>

typedef struct VVert {
    float x;
    float y;
    float z;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    int   clip;
    int   f24;
} VVert;

typedef struct Prim {
    struct Prim  *next;     /* +0x00 */
    unsigned char pad04;    /* +0x04 */
    unsigned char pad05;    /* +0x05 */
    unsigned char pad06;    /* +0x06 */
    unsigned char type;     /* +0x07 */
    unsigned int  ref8;     /* +0x08 */
    unsigned int  refC;     /* +0x0c */
    unsigned int  ref10;    /* +0x10 */
    unsigned int  ref14;    /* +0x14 */
    unsigned int  ref18;    /* +0x18 */
    unsigned int  ref1C;    /* +0x1c */
    unsigned int  ref20;    /* +0x20 */
    unsigned int  ref24;    /* +0x24 */
    unsigned int  ref28;    /* +0x28 */
    unsigned int  ref2C;    /* +0x2c */
} Prim;

extern int g_0051056c;
extern VVert g_00546c50[];
extern VVert *g_005d9410;
extern const char g_004b5cc8[];
extern int __cdecl fn_45b2b0(int level, const char *fmt, ...);

#define VERT(x) ((VVert *)((x) ^ 0xA5A5A5A5u))

static __inline int cull_tri(unsigned int r0, unsigned int r1, unsigned int r2)
{
    VVert *v0 = VERT(r0);
    if (v0 >= g_00546c50 && v0 <= g_005d9410) {
        if (v0->clip & VERT(r1)->clip & VERT(r2)->clip)
            return 1;
    }
    return 0;
}

static __inline int cull_quad(unsigned int r0, unsigned int r1,
                              unsigned int r2, unsigned int r3)
{
    VVert *v0 = VERT(r0);
    if (v0 >= g_00546c50 && v0 <= g_005d9410) {
        if (v0->clip & VERT(r1)->clip & VERT(r2)->clip & VERT(r3)->clip)
            return 1;
    }
    return 0;
}

void __fastcall t_454d20(Prim **head, Prim *p)
{
    int type;

    g_0051056c++;
    type = p->type;

    switch (type & ~3) {
    case 0x28:
        if (cull_quad(p->ref8, p->refC, p->ref10, p->ref14))
            return;
        break;
    case 0x20:
        if (cull_tri(p->ref8, p->refC, p->ref10))
            return;
        break;
    case 0x30:
        if (cull_tri(p->ref8, p->ref10, p->ref18))
            return;
        break;
    case 0x38:
        if (cull_quad(p->ref8, p->ref10, p->ref18, p->ref20))
            return;
        break;
    case 0x24:
        if (cull_tri(p->ref8, p->ref10, p->ref18))
            return;
        break;
    case 0x2C:
        if (cull_quad(p->ref8, p->ref10, p->ref18, p->ref20))
            return;
        break;
    case 0x34:
        if (cull_tri(p->ref8, p->ref14, p->ref20))
            return;
        break;
    case 0x3C:
        if (cull_quad(p->ref8, p->ref14, p->ref20, p->ref2C))
            return;
        break;
    case 0x40: break;
    case 0x48: break;
    case 0x4C: break;
    case 0x50: break;
    case 0x58: break;
    case 0x5C: break;
    case 0x60: break;
    case 0x64: break;
    case 0x68: break;
    case 0x70: break;
    case 0x74: break;
    case 0x78: break;
    case 0x7C: break;
    case 0x80: break;
    default:
        fn_45b2b0(0, g_004b5cc8, type);
        break;
    }

    p->next = *head;
    *head = p;
}
