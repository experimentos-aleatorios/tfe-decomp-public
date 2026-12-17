/*
 * src/g27/t_462260.c -- Clean C++ reconstruction of 0x00462260 (442 B / 448 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462260..0x00462420 (TU 27, Libsys3D, GAME).
 * - Semantics: TextureCache::Evict(unused, size) -- selects victim slot(s)
 *   according to replacement mode (0=FIFO, 1/2=lowest priority), frees texture
 *   handles via fn_465fb0, and when size != 0 returns blocks via fn_4790e0
 *   until fn_479280(size) succeeds.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

#include <stddef.h>

#define SLOT_COUNT 2000

struct CacheSlot {
    int handle;
    int next;
    int prio;
    int inuse;
    int locked;
    int reserved;
    int size;
};

extern "C" {
extern const char g_004b6ea4[];
extern unsigned char g_005e96e8[];
extern int g_007a1884;
extern int __cdecl fn_45b2b0(int level, const char *msg);
extern int __fastcall fn_465fb0(void *mgr, int handle);
}

struct Cache {
    char pad0[0x10];
    int mode;
    char pad14[4];
    CacheSlot slot[SLOT_COUNT];

    void fn_4790e0(int handle, int next);
    int fn_479280(int size);
    int find_slot();
    int t_462260(int unused, int size);
};

inline int Cache::find_slot()
{
    int i, best = -1, prio = 0x7fffffff;
    CacheSlot *p;

    switch (mode) {
    case 0:
        for (i = 0, p = slot; i < SLOT_COUNT; i++, p++)
            if (!p->inuse && p->handle && !p->locked)
                return i;
        return -1;
    case 1:
    case 2:
        for (i = 0, p = slot; i < SLOT_COUNT; i++, p++)
            if (!p->inuse && p->handle && !p->locked && p->prio < prio) {
                prio = p->prio;
                best = i;
            }
        return best;
    default:
        fn_45b2b0(0, g_004b6ea4);
        return -1;
    }
}

int Cache::t_462260(int unused, int size)
{
    int idx;

    if (size == 0) {
        CacheSlot *bs;
        idx = find_slot();
        if (idx == -1)
            return 0;
        bs = &slot[idx];
        g_007a1884 -= bs->size;
        fn_465fb0(g_005e96e8, bs->handle);
        bs->handle = 0;
        return 1;
    }
    for (;;) {
        CacheSlot *bs;
        int rc;
        idx = find_slot();
        if (idx == -1)
            return 0;
        bs = &slot[idx];
        g_007a1884 -= bs->size;
        fn_465fb0(g_005e96e8, bs->handle);
        fn_4790e0(bs->handle, slot[idx].next);
        bs->handle = 0;
        rc = fn_479280(size);
        if (rc)
            return rc;
    }
}
