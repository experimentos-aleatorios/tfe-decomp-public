/*
 * PORT NOTES:
 * - PC.EXE 0x4469c0 (TU24): fastcall idx=ECX, color ptr=EDX, byte flags on stack.
 * - Base RGB delta = g_004b5c58[0x15] + g_00a371c0 clamped to 255.
 * - flags bit 0 enables per-channel delta/mask override from the anim tables.
 * - Channel deltas are clamped to [0,255]; the result is masked and written back.
 */
typedef struct AnimInfo {
    unsigned int field0;
    unsigned int info;
    unsigned char pad[28];
} AnimInfo;

typedef union Color {
    unsigned int u;
    unsigned char b[4];
} Color;

typedef struct Deltas {
    short r, g, b;
} Deltas;

extern unsigned char *g_004b5c58;
extern AnimInfo *g_00a2fa00;
extern unsigned char *g_00a31f90;
extern int g_00a371c0;

void __fastcall t_4469c0(int idx, unsigned int *color, unsigned char flags)
{
    Color c;
    Deltas d;
    int base;
    unsigned int mask;
    int v;

    base = g_00a371c0 + g_004b5c58[0x15];
    if (base > 255)
        base = 255;
    d.r = (short)base;
    d.g = (short)base;
    d.b = (short)base;
    mask = 0xffffff;
    if (flags & 1) {
        unsigned int ent = (g_00a2fa00[idx].info >> 4) & 0x3f;
        if (ent != 0) {
            unsigned int *e = *(unsigned int **)(g_00a31f90 + ent * 28 + 0x24);
            if (e != 0) {
                mask = e[1];
                d.r = ((short *)e)[0];
                d.g = d.r;
                d.b = d.r;
                if (!(mask & 0xff))
                    d.r = 0;
                if (!(mask & 0xff00))
                    d.g = 0;
                if (!(mask & 0xff0000))
                    d.b = 0;
            }
        }
    }

    c.u = *color;
    v = c.b[0] + d.r;
    if (v > 255)
        c.b[0] = 255;
    else if (v < 0)
        c.b[0] = 0;
    else
        c.b[0] = (unsigned char)v;
    v = c.b[1] + d.g;
    if (v > 255)
        c.b[1] = 255;
    else if (v < 0)
        c.b[1] = 0;
    else
        c.b[1] = (unsigned char)v;
    v = c.b[2] + d.b;
    if (v > 255)
        c.b[2] = 255;
    else if (v < 0)
        c.b[2] = 0;
    else
        c.b[2] = (unsigned char)v;
    *color = c.u & mask;
}
