#include <malloc.h>
/*
 * PORT NOTES:
 * Target: PC.EXE @ 0x0041a9b0 (120 B code / 128 B span)
 * Region/TU: GAME / TU 11
 * Signature: int __fastcall t_41a9b0(ObjSrc *ecx, ObjDst *edx, short arg8, int argC)
 *   - ret 0x8 => 2 stack args
 *   - callee-saved: esi
 *   - frame: FPO, sub esp, 0
 * Semantics:
 *   - if (!ecx || ecx->f00 < 3) return 1;
 *   - init fields in ecx and edx from ecx->f18 data
 *   - compute distance via fn_41ae90(f06-f00, f08-f02), store result, store 0x4000 constants, return 0
 * Externs:
 *   - fn_41ae90: int __fastcall fn_41ae90(int a, int b);
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo
 */

typedef struct Obj18 {
    short f00;
    short f02;
    short f04;
    short f06;
    short f08;
} Obj18;

typedef struct ObjDst {
    short f00;
    short f02;
    short f04;
    unsigned char pad06[2];
    short f08;
    short f0a;
    unsigned char pad0c[4];
    short f10;
    short f12;
} ObjDst;

typedef struct ObjSrc {
    short f00;
    short f02;
    short f04;
    unsigned char pad06[4];
    short f0a;
    short f0c;
    unsigned char pad0e[10];
    Obj18 *f18;
} ObjSrc;

extern int __fastcall fn_41ae90(int a, int b);

int __fastcall t_41a9b0(ObjSrc *ecx, ObjDst *edx, short arg8, int argC)
{
    Obj18 *a;

    a = ecx->f18;
    if (ecx == 0 || ecx->f00 < 3) {
        return 1;
    }

    ecx->f02 = 0;
    ecx->f04 = (short)argC;
    edx->f00 = a->f00;
    edx->f02 = (short)(ecx->f0a + ecx->f0c);
    edx->f04 = (short)(-a->f02);

    {
        short r = (short)fn_41ae90((int)a->f06 - (int)a->f00, (int)a->f08 - (int)a->f02);
        edx->f12 = r;
        edx->f0a = r;
    }

    edx->f10 = 0x4000;
    edx->f08 = 0x4000;
    return 0;
}