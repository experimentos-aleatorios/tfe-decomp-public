/*
 * probes/r_40c780/cand.c -- Clean C reconstruction of 0x0040c780 (76 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0040c780..0x0040c7cc (TU 0, GAME).
 * - Semantics: Modifies a flag word on `a`, makes two fn_424b60 calls with
 *   (type 3 then 4, color 0x404040, 0), sets word at +0x38 on the second
 *   result if non-null, then calls fn_42e740(edi, 0x2666, 2, 0).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct ObjA {
    unsigned char pad0[2];
    unsigned short field2;
} ObjA;

typedef struct ObjB {
    unsigned char pad0[0x38];
    unsigned short field38;
} ObjB;

extern ObjB *__fastcall fn_424b60(ObjA *obj, int type, int color, int zero);
extern void __fastcall fn_42e740(int slot, int a, int b, int c);

void __fastcall t_40c780(ObjA *a, int b)
{
    ObjB *r;

    a->field2 += 0x20;
    fn_424b60(a, 3, 0x404040, 0);
    r = fn_424b60(a, 4, 0x404040, 0);
    if (r != 0) {
        r->field38 = 1;
    }
    fn_42e740(b, 0x2666, 2, 0);
}
