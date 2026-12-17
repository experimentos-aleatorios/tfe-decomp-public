/*
 * probes/r_46beb0/cand.c -- Clean C reconstruction of 0x0046beb0 (108 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046beb0..0x0046bf20 (TU 28).
 * - Semantics: 0x46beb0 sets sound position via COM-style vtable call at
 *   offset 0x34 on obj->field_3c. Early-outs if g_0079eec0 is NULL (returns 0).
 *   If g_00a89300 is set, logs "LS_SetSoundPosition" via fn_45b2b0 (cdecl);
 *   its return gates the vtable call. Otherwise proceeds. Returns 1 on vtable
 *   success (call returned 0), 0 on failure.
 *   0x46bf10 is a thin MessageBeep(0xFFFF) wrapper (IAT 0x4aa218).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /Gy- /c) under wibo 1.2.0.
 * EXTRA_FLAGS: /nologo /Gr /O2 /Gy- /c
 */

extern int g_0079eec0;
extern int g_00a89300;
extern const char g_004b7eb4[];
extern const char g_004b81a4[];

extern int __cdecl fn_45b2b0(int level, const char *file, const char *msg);

typedef struct Obj {
    char pad0[0x3c];
    void *field_3c;
} Obj;

typedef struct Vtbl {
    char pad0[0x34];
    int (__stdcall *fn34)(void *self, void *pos);
} Vtbl;

int __fastcall t_46beb0(Obj *obj, void *pos)
{
    int ok;
    void *inner;
    Vtbl *vt;

    if (g_0079eec0 == 0) {
        return 0;
    }

    if (g_00a89300 != 0) {
        ok = fn_45b2b0(8, g_004b7eb4, g_004b81a4);
    } else {
        ok = 1;
    }

    if (ok == 0) {
        return 0;
    }

    inner = obj->field_3c;
    vt = *(Vtbl **)inner;
    return vt->fn34(inner, pos) == 0;
}

extern int (__stdcall *g_004aa218)(unsigned int);

void __cdecl t_46bf10(void)
{
    g_004aa218(0xFFFFu);
}
