/*
 * src/g27/t_462090.c -- Clean C reconstruction of 0x00462090 (34 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462090..0x004620c0 (TU 27, GAME).
 * - Semantics: Tests bit `mask` in tilemap->bits[y >> 5][x >> 5] (at struct offset
 *   +0x8010, row stride 8 bytes); returns 1 if set, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 48/48 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct TileMap_462090 {
    unsigned char pad[0x8010];
    unsigned char bits[64][8];
} TileMap_462090;

int __fastcall t_462090(int y, int x, TileMap_462090 *map, unsigned char mask)
{
    return (map->bits[y >> 5][x >> 5] & mask) != 0;
}
