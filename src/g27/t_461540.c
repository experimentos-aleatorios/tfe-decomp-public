/* PORT NOTES: 0x00461540, TU 27 (149 B code / 160 B span).
 * index & 0x1f selects a 0x10054-byte TileBlock slot in g_005db3f0;
 * frees 0x2000 sub-handles then the main handle via fn_465fb0.
 * Compiler: MSVC 5.0 SP3 /nologo /Gr /O2 /c; __fastcall index in ECX.
 * Note: <stdio.h> mirrors the original TU 27 header set and sets symbol IDs
 * so MSVC 5.0 emits the exact [eax+edi+0x8008] SIB operand order.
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
    int mainHandle;
    unsigned char pad1[0x40];
    int subHandles[0x2000];
    void *data;
} TileBlock;

extern TileBlock *g_005db3f0;
extern unsigned char g_005e96e8[];
extern int __fastcall fn_465fb0(TexMgr *mgr, int handle);

int __fastcall t_461540(int index)
{
    int a;
    a = index & 0x1f;
    if (g_005db3f0[a].flag == 0)
        return 0;
    if (g_005db3f0[a].mainHandle != 0) {
        int i;
        for (i = 0; i < 0x2000; i++) {
            if (g_005db3f0[a].subHandles[i] != 0) {
                fn_465fb0((TexMgr *)g_005e96e8, g_005db3f0[a].subHandles[i]);
                g_005db3f0[a].subHandles[i] = 0;
            }
        }
        fn_465fb0((TexMgr *)g_005e96e8, g_005db3f0[a].mainHandle);
        g_005db3f0[a].mainHandle = 0;
    }
    return 1;
}
