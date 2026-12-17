/*
 * src/g31/t_477660.c -- Clean C++ reconstruction of 0x00477660 (681 B / 688 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00477660..0x00477910 (TU 31, Libsys3D, GAME).
 * - Semantics: GlideTexObj::Use() -- ensures the cache slot in g_007a1888 is
 *   resident (allocating/evicting via the free-list and uploading via
 *   fn_47b4e0/fn_458340, or loading via CacheEntry::fn_477d70 +
 *   Cache::fn_477ba0), then stores the active handle.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

extern "C" {
extern int g_006aebf4;
extern int g_007a1880;
extern int g_007a1884;
extern const char g_004b6cc4[];
extern const char g_004b6cf8[];
extern const char g_004b6dac[];
extern const char g_004b6dd4[];

extern void __cdecl fn_45b2b0(int level, const char *msg);
extern int __fastcall fn_458340(void);
extern int __cdecl fn_47b4e0(int a, int b, int c, int d, int e, int f);
extern void __cdecl fn_47b500(int handle);
}

struct CacheEntry {
    int handle;
    int aux;
    int priority;
    int removed;
    int used;
    int holder;
    int size;

    int fn_477d70();
    inline void upload() {
        g_006aebf4++;
        handle = fn_47b4e0(0, 0, 0, 0, holder + 0x24, 0);
        fn_458340();
        if (handle < 0) {
            g_007a1880 += size;
            handle = 0;
        } else {
            g_007a1884 += size;
        }
    }
};

struct Cache {
    int useFreeList;
    int pad04[3];
    int mode;
    int pad14;
    CacheEntry entries[2000];

    int fn_477ba0(int prio, int size);
    int fn_462420(int prio);
    void fn_4790e0(int handle, int aux);
    int fn_479280(int size);

    inline int evict(int prio, int size) {
        if (size == 0) {
            int idx = fn_462420(prio);
            if (idx == -1)
                return 0;
            CacheEntry *bs = &entries[idx];
            g_007a1884 -= bs->size;
            fn_47b500(bs->handle);
            fn_458340();
            bs->handle = 0;
            return 1;
        }
        for (;;) {
            int idx = fn_462420(prio);
            if (idx == -1)
                return 0;
            CacheEntry *bs = &entries[idx];
            g_007a1884 -= bs->size;
            fn_47b500(bs->handle);
            fn_458340();
            fn_4790e0(bs->handle, entries[idx].aux);
            bs->handle = 0;
            int h = fn_479280(size);
            if (h)
                return h;
        }
    }

    inline int load(int i) {
        if (!entries[i].used)
            fn_45b2b0(0, g_004b6dd4);
        if (entries[i].removed)
            fn_45b2b0(0, g_004b6dac);
        if (mode == 1)
            entries[i].priority = 0x7fffffff;

        if (!entries[i].handle) {
            CacheEntry *e = &entries[i];
            if (useFreeList) {
                int sz = entries[i].size;
                int h = fn_479280(sz);
                if (h) {
                    e->handle = h;
                    entries[i].aux = sz;
                } else {
                    e->handle = evict(entries[i].priority, sz);
                    if (!e->handle)
                        return 0;
                }
                e->upload();
            } else {
                while (!e->fn_477d70()) {
                    if (!fn_477ba0(entries[i].priority, 0))
                        return 0;
                }
            }
        }
        return 1;
    }

    inline int get_handle(int i) {
        if (!entries[i].used)
            fn_45b2b0(0, g_004b6cf8);
        if (entries[i].removed)
            fn_45b2b0(0, g_004b6cc4);
        if (entries[i].handle == 0)
            return -1;
        return entries[i].handle;
    }
};

extern "C" Cache g_007a1888;

struct SoundObj {
    int pad00[2];
    int idx;
    int pad0c[3];
    int busy;
    int pad1c;
    int current;
    int t_477660();
};

int SoundObj::t_477660()
{
    if (!busy) {
        if (g_007a1888.load(idx))
            current = g_007a1888.get_handle(idx);
        else
            current = -1;
    }
    return 1;
}
