/*
 * probes/r_466200/READABLE.c -- Clean C reconstruction of 0x00466200 (13 B + 3 B align = 16 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00466200..0x00466210 (TU 28, GAME region).
 * - Semantics: Loads a sub-object pointer from offset 0x5E8 of the input object,
 *   then performs a virtual/indirect call through that sub-object's function table
 *   at slot 11 (offset 0x2C), passing the sub-object pointer as the sole argument.
 *   The callee is __stdcall (tail-call; no stack cleanup after the call).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 16/16 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SubObj SubObj;

typedef void (__stdcall *pfn_vfunc)(SubObj *);

struct SubObj {
    pfn_vfunc *vtbl;          /* offset 0x00: function-table pointer */
};

typedef struct MainObj {
    char     pad[0x5E8];      /* preceding fields */
    SubObj  *sub;             /* offset 0x5E8 */
} MainObj;

void __fastcall t_466200(MainObj *p)
{
    SubObj *sub = p->sub;
    sub->vtbl[11](sub);
}
