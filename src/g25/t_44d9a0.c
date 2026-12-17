/*
 * src/g25/t_44d9a0.c -- Clean C reconstruction of 0x0044d9a0 (329 B code / 336 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0044d9a0..0x0044daf0 (TU 25, GAME), __fastcall(void).
 * - Semantics: Runs a 32-strip vertical screen-wipe transition effect, advancing
 *   each strip height by 5 up to 0x101 and submitting shaded GpuPrim quads via fn_4570e0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#include <string.h>
#pragma intrinsic(memset)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct GpuPrim {
    u32 tag;
    u8 r0,g0,b0,code;
    u16 x0,y0;
    u8 u0,v0,clut,pad0f;
    u16 x1,y1;
    u8 u1,v1,tpage,pad17;
    u16 x2,y2;
    u8 u2,v2,pad1e,pad1f;
    u16 x3,y3;
} GpuPrim;

typedef struct State {
    u8 pad0[3];
    u8 i;
    u8 count;
    u8 pad1[3];
    u16 w18;
    u8 pad2[6];
} State;

extern u8 g_00a380c0[];
extern u8 g_00a380d8;
extern void __fastcall fn_454bf0(void *p);
extern void __fastcall fn_4570e0(GpuPrim *p);

void __fastcall t_44d9a0(void)
{
    State st;
    GpuPrim prim;
    u16 table[32];
    u32 n;
    u16 *pw;
    u16 val;
    u16 x;
    u32 shade;

    g_00a380d8 = 0;
    fn_454bf0(g_00a380c0);
    memset(table, 0, sizeof(table));
    g_00a380d8 = 1;
    st.count = 1;
    if (table[31] >= 0x100) return;

    do {
        if (st.count > 0) {
            n = st.count;
            n &= 0xff;
            pw = table;
            do {
                *pw += 5;
                if (*pw >= 0x101) *pw = 0x101;
                pw++;
                --n;
            } while (n != 0);
        }

        st.i = 0;
        if (st.count > 0) {
            pw = table;
            do {
                val = *pw;
                st.w18 = (u16)(st.i * 10);
                fn_4570e0(&prim);

                prim.y2 = val;
                x = (u16)(st.w18 + 10);
                prim.y3 = val;
                prim.x1 = x;
                prim.x3 = x;
                shade = 0x80 - (val >> 1);
                pw++;
                prim.x0 = st.w18;
                prim.r0 = (u8)shade;
                prim.g0 = (u8)shade;
                prim.u0 = (u8)shade;
                prim.v0 = (u8)shade;
                prim.y0 = 0;
                prim.y1 = 0;
                prim.x2 = st.w18;
                prim.b0 = 0;
                prim.clut = 0;
                prim.u1 = 0;
                prim.v1 = 0;
                prim.tpage = 0;
                prim.u2 = 0;
                prim.v2 = 0;
                prim.pad1e = 0;
                st.i++;
            } while (st.i < st.count);
        }

        st.count++;
        if (st.count > 0x20) st.count = 0x20;
    } while (table[31] < 0x100);
}
