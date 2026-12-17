/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004614c0..0x00461540 (TU 27, 122 B code / 128 B span).
 * - Semantics: Releases all 8,192 tile handles in TileBlock g_005db3f0[id & 0x1f]
 *   plus the block's own handle via fn_465fb0, zeroing each slot.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <stdio.h>

typedef struct TexMgr {
    char pad0[0x5f4];
    void *head;
} TexMgr;

typedef struct TileBlock {
    int state;
    int handle;
    int tiles[8192];
    int flag;
    unsigned char pad1[0x8044];
    void *data;
} TileBlock;

extern TileBlock *g_005db3f0;
extern unsigned char g_005e96e8[];
extern int __fastcall fn_465fb0(TexMgr *mgr, int handle);

int __fastcall t_4614c0(int id)
{
    int a = id & 0x1f;
    if (g_005db3f0[a].handle != 0) {
        int i;
        for (i = 0; i < 0x2000; i++) {
            int h = g_005db3f0[a].tiles[i];
            if (h != 0) {
                fn_465fb0((TexMgr *)g_005e96e8, h);
                g_005db3f0[a].tiles[i] = 0;
            }
        }
        fn_465fb0((TexMgr *)g_005e96e8, g_005db3f0[a].handle);
        g_005db3f0[a].handle = 0;
    }
    return 1;
}
