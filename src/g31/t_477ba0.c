/*
 * src/g31/t_477ba0.c -- Clean C++ reconstruction of 0x00477ba0 (452 B / 464 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477ba0..0x00477d70 (TU 31, Libsys3D, GAME).
 * - Semantics: CacheMgr::Evict(unused, size) -- selects victim slot(s)
 *   according to replacement mode (0=FIFO, 1/2=lowest priority), frees handles
 *   via fn_47b500/fn_458340, and when size != 0 returns blocks via fn_4790e0
 *   until fn_479280(size) succeeds.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

#include <stddef.h>

#define CACHE_SLOTS 2000

struct CacheEntry {
    int handle;
    int aux;
    int cost;
    int removed;
    int locked;
    int pad14;
    int size;
};

extern "C" {
extern int g_007a1884;
extern const char g_004b6ea4[];
extern void __cdecl fn_45b2b0(int level, const char *message);
extern void __cdecl fn_47b500(int handle);
extern int __fastcall fn_458340(void);
}

struct CacheMgr {
    int pad00[4];
    int mode;
    int pad14;
    CacheEntry entries[CACHE_SLOTS];

    void fn_4790e0(int handle, int aux);
    int fn_479280(int size);
    int select_victim(int m);
    int t_477ba0(int unused, int size);
};

inline int CacheMgr::select_victim(int m)
{
    CacheEntry *e;
    int i, victim = -1, lowest = 0x7fffffff;

    switch (m) {
    case 0:
        for (i = 0, e = entries; i < CACHE_SLOTS; i++, e++) {
            if (e->removed == 0 && e->handle != 0 && e->locked == 0)
                return i;
        }
        return -1;
    case 1:
    case 2:
        for (i = 0, e = entries; i < CACHE_SLOTS; i++, e++) {
            if (e->removed == 0 && e->handle != 0 && e->locked == 0 && e->cost < lowest) {
                lowest = e->cost;
                victim = i;
            }
        }
        return victim;
    default:
        fn_45b2b0(0, g_004b6ea4);
        return -1;
    }
}

int CacheMgr::t_477ba0(int unused, int size)
{
    CacheEntry *e;
    int idx, v;

    if (size == 0) {
        idx = select_victim(mode);
        if (idx == -1)
            return 0;
        e = &entries[idx];
        g_007a1884 -= e->size;
        fn_47b500(e->handle);
        fn_458340();
        e->handle = 0;
        return 1;
    }
    for (;;) {
        idx = select_victim(mode);
        if (idx == -1)
            return 0;
        e = &entries[idx];
        g_007a1884 -= e->size;
        fn_47b500(e->handle);
        fn_458340();
        fn_4790e0(e->handle, entries[idx].aux);
        e->handle = 0;
        v = fn_479280(size);
        if (v != 0)
            return v;
    }
}
