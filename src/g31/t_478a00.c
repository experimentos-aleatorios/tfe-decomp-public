/*
 * src/g31/t_478a00.c -- Clean C++ reconstruction of 0x00478a00 (736 B / 736 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00478a00..0x00478ce0 (TU 31, Libsys3D, GAME).
 * - Semantics: MeshObj::Use() -- ensures the cache slot in g_007af368 is
 *   resident (allocating/evicting via the free-list and uploading via
 *   fn_477e50, or retrying upload + Cache::fn_478f30), then stores the active
 *   handle.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

extern "C" {
extern int g_007bce48;
extern int g_007a1884;
extern int g_006aebf4;
extern const char g_004b6cc4[];
extern const char g_004b6cf8[];
extern const char g_004b6dac[];
extern const char g_004b6dd4[];

extern void __cdecl fn_45b2b0(int level, const char *msg);
extern int __fastcall fn_477e50(void *src);
extern void __fastcall fn_477f80(int handle);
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
};

struct Cache {
    int useFreeList;
    int pad04[3];
    int mode;
    int pad14;
    CacheEntry entries[2000];

    int fn_478f30(int prio, int size);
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
            fn_477f80(bs->handle);
            bs->handle = 0;
            return 1;
        }
        for (;;) {
            int idx = fn_462420(prio);
            if (idx == -1)
                return 0;
            CacheEntry *bs = &entries[idx];
            g_007a1884 -= bs->size;
            fn_477f80(bs->handle);
            fn_4790e0(bs->handle, entries[idx].aux);
            bs->handle = 0;
            int h = fn_479280(size);
            if (h)
                return h;
        }
    }

    inline int load(int i) {
        Cache *c = this;
        if (!c->entries[i].used)
            fn_45b2b0(0, g_004b6dd4);
        if (c->entries[i].removed)
            fn_45b2b0(0, g_004b6dac);
        if (c->mode == 1)
            c->entries[i].priority = 0x7fffffff;

        if (!c->entries[i].handle) {
            if (c->useFreeList) {
                int sz = c->entries[i].size;
                int h = c->fn_479280(sz);
                if (h) {
                    c->entries[i].handle = h;
                    c->entries[i].aux = sz;
                } else {
                    c->entries[i].handle = c->evict(c->entries[i].priority, sz);
                    if (!c->entries[i].handle)
                        return 0;
                }
                c->entries[i].handle = fn_477e50(c->entries[i].holder->src);
                g_007bce48++;
                g_007a1884 += c->entries[i].size;
                g_006aebf4++;
            } else {
                c->entries[i].handle = fn_477e50(c->entries[i].holder->src);
                g_007bce48++;
                g_007a1884 += c->entries[i].size;
                g_006aebf4++;
                while (!c->entries[i].handle) {
                    if (!c->fn_478f30(c->entries[i].priority, 0))
                        return 0;
                    c->entries[i].handle = fn_477e50(c->entries[i].holder->src);
                    g_007bce48++;
                    g_007a1884 += c->entries[i].size;
                    g_006aebf4++;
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

extern "C" Cache g_007af368;

struct MeshObj {
    int pad00[2];
    int idx;
    int pad0c[4];
    int flag1c;
    int pad20;
    int current;
    int t_478a00();
};

int MeshObj::t_478a00()
{
    if (!flag1c) {
        if (g_007af368.load(idx))
            current = g_007af368.get_handle(idx);
        else
            current = -1;
    }
    return 1;
}
