/*
 * src/g27/t_461080.c -- Clean C++ reconstruction of 0x00461080 (636 B / 640 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00461080..0x00461300 (TU 27, Libsys3D, GAME).
 * - Semantics: TexObj::Use() -- ensures the texture's cache slot in g_005db3f8
 *   is resident (allocating/evicting via the free-list or loading via
 *   CacheEntry::fn_4624b0 + Cache::fn_462260), then sets current handle.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

extern "C" {
extern unsigned char g_005e96e8[];
extern int g_005e8ed8;
extern int g_006aebf4;
extern int g_007a1884;
extern const char g_004b6cc4[];
extern const char g_004b6cf8[];
extern const char g_004b6dac[];
extern const char g_004b6dd4[];

extern void __cdecl fn_45b2b0(int level, const char *msg);
extern int __fastcall fn_465ab0(void *mgr, void *src);
extern int __fastcall fn_465fb0(void *mgr, int handle);
}

struct TexHolder {
    int pad[3];
    void *src;
};

struct CacheEntry {
    int handle;
    int aux;
    int priority;
    int removed;
    int used;
    TexHolder *holder;
    int size;

    int fn_4624b0();
    inline void upload() {
        handle = fn_465ab0(g_005e96e8, holder->src);
        g_005e8ed8++;
        g_007a1884 += size;
        g_006aebf4++;
    }
};

struct Cache {
    int useFreeList;
    int pad04[3];
    int mode;
    int pad14;
    CacheEntry entries[2000];

    int fn_462260(int prio, int size);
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
            fn_465fb0(g_005e96e8, bs->handle);
            bs->handle = 0;
            return 1;
        }
        for (;;) {
            int idx = fn_462420(prio);
            if (idx == -1)
                return 0;
            CacheEntry *bs = &entries[idx];
            g_007a1884 -= bs->size;
            fn_465fb0(g_005e96e8, bs->handle);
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
                while (!e->fn_4624b0()) {
                    if (!fn_462260(entries[i].priority, 0))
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

extern "C" Cache g_005db3f8;

struct TexObj {
    int pad00[2];
    int idx;
    int pad0c[4];
    int flag1c;
    int pad20;
    int current;
    int t_461080();
};

int TexObj::t_461080()
{
    if (!flag1c) {
        if (g_005db3f8.load(idx))
            current = g_005db3f8.get_handle(idx);
        else
            current = -1;
    }
    return 1;
}
