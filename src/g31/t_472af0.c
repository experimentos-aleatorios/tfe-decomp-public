/*
 * probes/r_472af0/cand.c -- Clean C reconstruction of 0x00472af0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00472af0..0x00472b64 (116 B code, 128 B span, TU 31, GAME).
 * - Semantics: Reads D3D display mode from object at ecx+4 via vtable call [eax+0x30]
 *   (GetDisplayMode). On failure, formats error via fn_471770/fn_45b2b0 and returns 0.
 *   On success, calls fn_472f20 with pointer to ddpfPixelFormat at esp+0x4c and returns
 *   1 if result == 2, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Hints: Inline memset (rep stos), #pragma intrinsic(memset), #include <string.h>.
 */

#include <string.h>
#pragma intrinsic(memset)

extern int __cdecl fn_45b2b0(int a1, int a2, int a3);
extern int __fastcall fn_471770(int hr);
extern int __fastcall fn_472f20(void *p);
extern char g_004bc638[];

typedef struct Obj472af0 {
    unsigned char pad0[4];
    void *d3dObj; /* +4 */
} Obj472af0;

int __fastcall t_472af0(Obj472af0 *self)
{
    unsigned int buf[27]; /* 0x6c bytes */
    void *d3dObj;
    int hr;
    void **vtbl;

    d3dObj = self->d3dObj;
    if (d3dObj == 0) {
        return 0;
    }

    memset(buf, 0, sizeof(buf));
    buf[0] = 0x6c;
    buf[1] = 0xff9ee;

    vtbl = *(void ***)d3dObj;
    hr = ((int (__stdcall *)(void *, void *))vtbl[12])(d3dObj, buf);
    if (hr != 0) {
        fn_45b2b0(7, (int)g_004bc638, fn_471770(hr));
        return 0;
    }

    return fn_472f20(&buf[18]) == 2;
}