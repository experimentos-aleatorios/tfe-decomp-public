/*
 * src/g26/t_4574f0.c -- Clean C++ reconstruction of 0x004574f0 (149 B / 160 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004574f0..0x00457590 (TU 26, Libsys3D, GAME).
 * - Semantics: Texture upload wrapper. Rejects non-256x256 textures on non-type-1
 *   devices unless g_004b5fec is set; otherwise pre-processes via fn_45f880 and
 *   delegates to World::fn_4546f0 (__thiscall) on g_004c6584.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /TP /c) under wibo 1.2.0.
 * - EXTRA_FLAGS: /nologo /Gr /O2 /TP /c
 */

struct World {
    int fn_4546f0(int w, int h, int m, int a1, int arg2, int arg3, int arg1);
};

struct GfxObj {
    int type;
};

extern "C" {
extern int g_004b5fec;
extern World *g_004c6584;
extern void *g_005ea754;
extern void __fastcall fn_45f880(int, int, int, int, int);
}

extern "C" short __fastcall t_4574f0(int a1, int a2, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    if (((GfxObj *)g_005ea754)->type != 1 && g_004b5fec == 0) {
        if (arg4 != 0x100 && arg5 != 0x100)
            return 0;
    }
    if (arg4 != 0x100 && arg5 != 0x100) {
        fn_45f880(arg2, arg3, arg4, arg5, a2);
    }
    return (short)g_004c6584->fn_4546f0(arg4, arg5, 1 << (a2 + 2), a1, arg2, arg3, arg1);
}
