/*
 * probes/r_45c880/cand.c -- Clean C reconstruction of 0x0045c880 (83 B code / 96 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c880..0x0045c8e0 (TU 27, 96 B span incl. 13 NOPs).
 * - Semantics: Initializes an object at ECX (this) with a second arg in EDX.
 *   If this != g_00a86160, memset 0x16b dwords (0x5ac bytes) to 0.
 *   Calls fn_4730f0() to get a source buffer, copies 0xc0 dwords (0x300 bytes)
 *   into this+0x0c, sets fields at +0,+4,+8, calls fn_472700(this, arg), returns 1.
 * - Callees: fn_4730f0 (no args, returns ptr), fn_472700 (thiscall: ecx=this, edx=arg).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Block0x300 {
    unsigned int d[0xC0];
} Block0x300;

typedef struct Obj45c880 {
    int field0;
    int field4;
    int field8;
    Block0x300 data;
} Obj45c880;

extern unsigned char g_00a86160[];
extern Block0x300 * __fastcall fn_4730f0(void);
extern void __fastcall fn_472700(Obj45c880 *obj, void *arg);

int __fastcall t_45c880(Obj45c880 *obj, void *arg)
{
    if (obj != (Obj45c880 *)g_00a86160) {
        unsigned int *p = (unsigned int *)obj;
        unsigned int i;
        for (i = 0; i < 0x16b; i++) {
            p[i] = 0;
        }
    }

    obj->data = *fn_4730f0();

    obj->field0 = 0;
    obj->field4 = 0;
    obj->field8 = 1;
    fn_472700(obj, arg);
    return 1;
}
