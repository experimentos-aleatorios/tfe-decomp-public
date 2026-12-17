/*
 * probes/r_46bdf0/READABLE.c -- clean C reconstruction of PC.EXE @ 0x0046bdf0 (73 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046bdf0..0x0046be39 (TU 28, GAME).
 * - Semantics: If g_0079eec0 is nonzero and p->f3C is non-null, optionally
 *   subtracts p->f04 from g_00546b54 when p->f44==8, invokes vtable slot 2
 *   on p->f3C (one object-pointer argument), clears p->f3C, and decrements
 *   g_0079eec4. Returns 0.
 * - Struct S46Obj layout inferred from disassembly offsets (+0x04, +0x3C, +0x44).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (80 B span, 73 B code, 0 differing, 5 relocs),
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

typedef struct S46Obj S46Obj;
typedef struct S46Vtbl S46Vtbl;

struct S46Vtbl {
    void (__stdcall *slot0)(S46Obj *);
    void (__stdcall *slot1)(S46Obj *);
    void (__stdcall *slot2)(S46Obj *);
};

struct S46Obj {
    char pad00[0x04];
    unsigned int f04;       /* +0x04 */
    char pad08[0x34];       /* +0x08 .. +0x3B */
    S46Obj *f3C;            /* +0x3C */
    char pad40[0x04];       /* +0x40 */
    unsigned int f44;       /* +0x44 */
};

extern int g_0079eec0;
extern int g_0079eec4;
extern unsigned int g_00546b54;

int __fastcall t_46bdf0(S46Obj *p)
{
    S46Obj *q;

    if (g_0079eec0 == 0) {
        return 0;
    }

    q = p->f3C;
    if (q != 0) {
        if (p->f44 == 8) {
            g_00546b54 -= p->f04;
        }
        q = p->f3C;
        (*(S46Vtbl **)q)->slot2(q);
        p->f3C = 0;
        g_0079eec4--;
    }
    return 0;
}
