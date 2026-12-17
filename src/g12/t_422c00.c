/*
 * probes/r_422c00/READABLE.c -- Clean C reconstruction of 0x00422c00
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00422c00..0x00422cbe (TU 12, 190 B code / 192 B span).
 * - Semantics: Re-initialises the two draw primitives g_00a38130 and g_00a4a0c8 with
 *   mode 0x845 (fn_454cf0), then fills a 32-byte stack local with four 8-byte quads
 *   that tile a 1024x512 area as a 2x2 grid of 512x256 tiles, at origins
 *   (0,0), (512,0), (0,256) and (512,256).  Each quad is handed to fn_458310 with
 *   no flags, and the batch is committed with fn_457140(0).
 * - Globals: g_00a38130 / g_00a4a0c8 - the two draw-primitive descriptors; declared
 *   as ints and passed by address, matching the sibling reconstruction of 0x436610.
 * - Structs: Quad - four shorts (8 B) describing a rectangle as origin plus size; the
 *   local array of four occupies 32 B of the 0x24-byte frame (MSVC 5.0 places it at
 *   frame+4 for its 8-byte local alignment).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 192/192 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct Quad {
    short x;
    short y;
    short w;
    short h;
} Quad;

extern int g_00a38130;
extern int g_00a4a0c8;

extern void __fastcall fn_454cf0(int *prim, int mode);
extern void __fastcall fn_458310(Quad *quad, unsigned char flags, int a3, int a4);
extern void __fastcall fn_457140(int mode);

void __fastcall t_422c00(void)
{
    Quad tiles[4];

    fn_454cf0(&g_00a38130, 0x845);
    fn_454cf0(&g_00a4a0c8, 0x845);

    tiles[0].x = 0;
    tiles[0].y = 0;
    tiles[0].w = 0x200;
    tiles[0].h = 0x100;

    tiles[1].x = 0x200;
    tiles[1].y = 0;
    tiles[1].w = 0x200;
    tiles[1].h = 0x100;

    tiles[2].x = 0;
    tiles[2].y = 0x100;
    tiles[2].w = 0x200;
    tiles[2].h = 0x100;

    tiles[3].x = 0x200;
    tiles[3].y = 0x100;
    tiles[3].w = 0x200;
    tiles[3].h = 0x100;

    fn_458310(&tiles[0], 0, 0, 0);
    fn_458310(&tiles[1], 0, 0, 0);
    fn_458310(&tiles[2], 0, 0, 0);
    fn_458310(&tiles[3], 0, 0, 0);

    fn_457140(0);
}
