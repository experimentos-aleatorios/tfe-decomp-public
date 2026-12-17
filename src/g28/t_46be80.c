/*
 * probes/r_46be80/READABLE.c -- Clean C reconstruction of 0x0046be80 (38 B code / 48 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046be80..0x0046beb0 (TU 28, GAME region).
 * - Semantics: If global g_0079eec0 is null, returns 0. Otherwise calls
 *   vtable method at offset 0x10 on this->obj3C (offset 0x3c) with
 *   (obj, edx_param, &local_out) and returns 1 if the call returns 0, else 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

typedef struct Obj3C {
    int (__stdcall **vt)(struct Obj3C *self, void *param, int *out);
} Obj3C;

typedef struct This46BE80 {
    char pad[0x3C];
    Obj3C *obj3C;
} This46BE80;

extern int g_0079eec0;

int __fastcall t_46be80(This46BE80 *self, void *param)
{
    int local;

    if (g_0079eec0 == 0) {
        return 0;
    }

    {
        Obj3C *obj = self->obj3C;
        if (obj->vt[4](obj, param, &local) == 0) {
            return 1;
        }
        return 0;
    }
}
