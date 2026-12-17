/*
 * src/g28/t_463fd0.c -- Clean C reconstruction of 0x00463fd0 (190 B / 192 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00463fd0..0x00464090 (TU 28, GAME), plus 4 B .rdata
 *   literal at 0x004aa3b0..0x004aa3b4 (1.0f / 255.0f = 0x3b808081).
 * - Semantics: Stores RGB fog color bytes in g_005e9df4..g_005e9df6, forwards
 *   normalized floats ((float)r)/255.0f, ((float)g)/255.0f, ((float)b)/255.0f
 *   to fn_465990, and when g_00546ad4 is set configures Direct3D fog render
 *   states (D3DRENDERSTATE_FOGENABLE=0x1c, D3DRENDERSTATE_FOGCOLOR=0x22) via
 *   IDirect3DDevice2::SetRenderState (vtable slot 0x17).
 * - Cleanly redeems the former HELD_BACK.md entry without any union/address
 *   aliasing workaround.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern unsigned char g_005e9df4;
extern unsigned char g_005e9df5;
extern unsigned char g_005e9df6;
extern unsigned char g_005e96e8[];
extern int g_00546ad4;

typedef struct Dev463fd0 {
    int (__stdcall **vtbl)(void *, int, int);
} Dev463fd0;

extern Dev463fd0 *g_005e9cd0;
extern void __fastcall fn_465990(void *ecx, int edx, float r, float g, float b);

void __fastcall t_463fd0(unsigned char r, unsigned char g, unsigned char b)
{
    g_005e9df4 = r;
    g_005e9df5 = g;
    g_005e9df6 = b;

    fn_465990(g_005e96e8, 0,
              ((float)r) / 255.0f,
              ((float)g) / 255.0f,
              ((float)b) / 255.0f);

    if (g_00546ad4) {
        Dev463fd0 *dev = g_005e9cd0;
        dev->vtbl[0x17](dev, 0x1c, 1);
        dev = g_005e9cd0;
        dev->vtbl[0x17](dev, 0x22, ((int)r << 16) | ((int)g << 8) | (int)b);
    }
}
