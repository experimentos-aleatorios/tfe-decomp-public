/*
 * src/g27/t_460000.c -- Clean C++ reconstruction of 0x00460000 (359 B / 368 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00460000..0x00460170 (TU 27, Libsys3D, GAME).
 * - Semantics: Constructor for the 0x84-byte surface bank element (paired with
 *   destructor t_460170): allocates 16 TexSurf objects (each selecting its
 *   backend driver descriptor based on *g_005ea754), resets count = 0 and
 *   ids[16] = -1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /GX /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /GX /c
 */

#include <string.h>
#pragma intrinsic(memset)

extern "C" {
extern int *g_005ea754;
extern int g_005e8edc;
extern const char g_004b6c80[];
extern int g_004aa310;
extern int g_004aa338;
extern int g_004aa360;

extern void __cdecl fn_45b2b0(int level, const char *msg);
}

struct HwDesc28 {
    void *vtable;
    int field_04;
    int pad08[5];
    int active;
    int pad20;
    int handle;

    inline HwDesc28(void *vt) {
        vtable = vt;
        handle = -1;
        active = 1;
        field_04 = 0;
    }
};

struct HwDesc34 {
    void *vtable;
    int field_04;
    int pad08[4];
    int active;
    int pad1c;
    int handle;
    int pad24[4];

    inline HwDesc34(void *vt) {
        vtable = vt;
        handle = -1;
        active = 1;
        field_04 = 0;
    }
};

struct TexSurf {
    int width;
    int height;
    int origin_x;
    int origin_y;
    int flags;
    int state;
    void *hw;

    inline TexSurf() {
        height = 0x100;
        width = 0x100;
        origin_y = 0;
        origin_x = 0;
        flags = 0;
        if (!g_005ea754) {
            fn_45b2b0(0, g_004b6c80);
        }
        switch (*g_005ea754) {
        case 2:
            if (g_005e8edc != 1) {
                hw = new HwDesc28(&g_004aa310);
            }
            break;
        case 3:
            hw = new HwDesc34(&g_004aa338);
            break;
        case 4:
            hw = new HwDesc28(&g_004aa360);
            break;
        default:
            hw = 0;
            break;
        }
        state = -1;
    }
};

struct t_460000 {
    TexSurf *surfs[16];
    int count;
    int ids[16];

    t_460000();
};

t_460000::t_460000()
{
    int i;
    for (i = 0; i < 16; i++) {
        surfs[i] = new TexSurf;
    }
    count = 0;
    memset(ids, -1, sizeof(ids));
}
