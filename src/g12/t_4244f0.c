/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004244f0..0x00424590 (TU 12, 150 B code / 160 B span).
 * - Semantics: Initializes sprite/particle record type 0x1d with clamped scale [100..250]
 *   and RGBA byte fill, then assigns f36 via fn_44f5f0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */
#include <string.h>
struct Obj10;
typedef struct Src { short a,b,c; } Src;
typedef struct Dst { short f0; unsigned char pad02[14]; struct Obj10* f10; short f14,f16,f18; unsigned char pad1a[18]; short f2c,f2e,f30; unsigned char pad32[4]; short f36,f38; unsigned char pad3a[4]; short f3e; unsigned char pad40[4]; unsigned int f44; } Dst;
struct Obj10 { unsigned char pad[4]; void* field4; };
extern struct Obj10* g_00a319cc;
extern short __fastcall fn_44f5f0(void* p, int z);
void __fastcall t_4244f0(Src* src, Dst* dst, int unused, int val)
{
    dst->f10 = g_00a319cc;
    if (g_00a319cc == 0) return;
    dst->f14 = src->a;
    dst->f16 = src->b;
    dst->f18 = src->c;
    dst->f38 = 0;
    dst->f3e = 0;
    dst->f0 = 0x1d;
    if (val > 0xfa) val = 0xfa;
    if (val < 0x64) val = 0x64;
    dst->f30 = (short)val;
    dst->f2e = (short)val;
    dst->f2c = (short)val;
    {
        int computed = (val / 2) + 0x20;
        if (computed <= 0xff) {
            memset(&dst->f44, computed, 4);
        }
    }
    dst->f36 = fn_44f5f0(((struct Obj10*)dst->f10)->field4, 0);
}
