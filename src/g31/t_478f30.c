/*
 * src/g31/t_478f30.c -- Clean C++ reconstruction of 0x00478f30 (432 B / 432 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00478f30..0x004790e0 (TU 31, Libsys3D, GAME).
 * - Semantics: Cache::Evict(reserved, transfer) -- selects victim slot(s)
 *   according to priorityMode (0=FIFO, 1/2=lowest priority), releases objects
 *   via fn_477f80, and when transfer != 0 returns blocks via fn_4790e0 until
 *   fn_479280(transfer) succeeds.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

#include <stddef.h>

#define CACHE_SLOTS 2000

struct CacheEntry {
    int object;
    int aux;
    int priority;
    int lock;
    int loaded;
    int reserved;
    int size;
};

extern "C" {
extern int g_007a1884;
extern const char g_004b6ea4[];
extern void __cdecl fn_45b2b0(int level, const char *message);
extern void __fastcall fn_477f80(int object);
}

struct Cache {
    int pad00[4];
    int priorityMode;
    int pad14;
    CacheEntry entries[CACHE_SLOTS];

    void fn_4790e0(int obj, int aux);
    int fn_479280(int size);
    int select_victim(int mode);
    int t_478f30(int reserved, int transfer);
};

inline int Cache::select_victim(int mode)
{
    CacheEntry *entry;
    int i, victim = -1, lowest = 0x7fffffff;

    switch (mode) {
    case 0:
        for (i = 0, entry = entries; i < CACHE_SLOTS; i++, entry++) {
            if (entry->lock == 0 && entry->object != 0 && entry->loaded == 0)
                return i;
        }
        return -1;
    case 1:
    case 2:
        for (i = 0, entry = entries; i < CACHE_SLOTS; i++, entry++) {
            if (entry->lock == 0 && entry->object != 0 && entry->loaded == 0 && entry->priority < lowest) {
                lowest = entry->priority;
                victim = i;
            }
        }
        return victim;
    default:
        fn_45b2b0(0, g_004b6ea4);
        return -1;
    }
}

int Cache::t_478f30(int reserved, int transfer)
{
    CacheEntry *entry;
    int victim, moved;

    if (transfer == 0) {
        victim = select_victim(priorityMode);
        if (victim == -1)
            return 0;
        entry = &entries[victim];
        g_007a1884 -= entry->size;
        fn_477f80(entry->object);
        entry->object = 0;
        return 1;
    }
    for (;;) {
        victim = select_victim(priorityMode);
        if (victim == -1)
            return 0;
        entry = &entries[victim];
        g_007a1884 -= entry->size;
        fn_477f80(entry->object);
        fn_4790e0(entry->object, entries[victim].aux);
        entry->object = 0;
        moved = fn_479280(transfer);
        if (moved != 0)
            return moved;
    }
}
