/*
 * src/g31/t_4773a0.c -- Clean C++ reconstruction of 0x004773a0 (693 B code / 704 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004773a0..0x00477660 (TU 31, Libsys3D, GAME).
 * - Semantics: GlideTexObj::Create(TexDesc *) -- validates 32-bit square PVR
 *   texture dimensions (32/64/128/256), builds an "IMAP" descriptor, converts
 *   via fn_47b560 into this->buf, registers the texture slot in texture cache
 *   g_007a1888 via Cache::add (recording size via fn_47b520 and CacheEntry::get_size),
 *   and bumps texture counter g_007af364.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

extern "C" {
extern int g_007af364;
extern const char g_004b6d78[];
extern const char g_004bdcd4[];
extern const char g_004bdcf8[];
extern const char g_004bdd18[];
extern const char g_004bdd48[];
extern const char g_004bdd74[];

extern int __cdecl fn_45b2b0(int level, const char *msg);
extern void __cdecl fn_45b3c0(const char *msg);
extern int __cdecl fn_47b520(void *buf);
extern int __cdecl fn_47b560(int pages, int code, int a, int b, void *c, void *info, void *buf);
}

struct PvrImgDesc {
    char tag[4];
    int width;
    int height;
    void *data;
};

struct TexDesc {
    int pad0;
    int width;
    int height;
    void *data;
    int pad10[3];
    int depth;
    int pad20[3];
    int bpp;
};

struct GlideTexObj;

struct CacheEntry {
    int handle;
    int aux;
    int priority;
    int removed;
    int used;
    GlideTexObj *holder;
    int size;

    inline int get_size() { return size; }
};

struct Cache {
    int useFreeList;
    int pad04[3];
    int mode;
    int pad14;
    CacheEntry entries[2000];
    int count;
    int total;

    inline int add(GlideTexObj *obj, void *buf) {
        int i = 0;
        if (count >= 1999) {
            fn_45b2b0(0, g_004b6d78);
        } else {
            while (!entries[i].removed)
                i++;
            entries[i].holder = obj;
            entries[i].size = fn_47b520(buf);
            entries[i].removed = 0;
            entries[i].aux = entries[i].get_size();
            entries[i].handle = 0;
            count++;
        }
        return i;
    }
};

extern "C" Cache g_007a1888;

struct GlideTexObj {
    int pad00[2];
    int index;
    int pad0c[6];
    char buf[16];
    int t_4773a0(TexDesc *tex);
};

int GlideTexObj::t_4773a0(TexDesc *tex)
{
    int pages;
    int width;
    int code;
    PvrImgDesc local;

    if (!tex)
        return 0;
    if (tex->bpp == 0x2000)
        pages = 1;
    else if (tex->bpp == 0x1000)
        pages = 4;
    else {
        fn_45b3c0(g_004bdcd4);
        return 0;
    }
    if (tex->width != tex->height)
        fn_45b2b0(0, g_004bdd74);
    if (tex->depth != 32)
        fn_45b2b0(0, g_004bdd48);
    width = tex->width;
    switch (width) {
    case 32: code = 0; break;
    case 64: code = 1; break;
    case 128: code = 2; break;
    case 256: code = 3; break;
    default:
        fn_45b2b0(0, g_004bdcf8);
        return 0;
    }
    local.tag[0] = 'I';
    local.tag[1] = 'M';
    local.tag[2] = 'A';
    local.tag[3] = 'P';
    local.width = width;
    local.height = tex->height;
    local.data = tex->data;
    if (fn_47b560(pages, code, 0, 0, &local, 0, buf) < 0) {
        fn_45b2b0(0, g_004bdd18);
        return 0;
    }
    index = g_007a1888.add(this, buf);
    g_007af364++;
    return 1;
}
