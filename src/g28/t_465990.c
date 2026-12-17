/*
 * probes/r_465990/cand.c -- Clean C reconstruction of 0x00465990
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00465990..0x004659e2 (82 B code / 96 B span, TU 28).
 * - Semantics: Validates device pointer (ecx) and its background material at +0x60c;
 *   on null, calls fn_45b2b0 with diagnostic strings. Then forwards to fn_465640
 *   with background material as ecx, param2 as edx, and three stack args.
 * - Calling convention: __fastcall (ecx=device, edx=param2), 3 stack args (ret 0xc).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Device {
    unsigned char pad0[0x60c];
    void *backgroundMaterial; /* +0x60c */
} Device;

extern const char g_004b7a34[]; /* "Invalid back ground material" */
extern const char g_004b7a54[]; /* "Invalid Device pointer" */

extern void __cdecl fn_45b2b0(int param, const char *msg);
extern void __fastcall fn_465640(void *material, float param2, int a3, int a4, int a5);

void __fastcall t_465990(Device *device, float param2, int a3, int a4, int a5)
{
    if (device == 0) {
        fn_45b2b0((int)device, g_004b7a54);
    }

    if (device->backgroundMaterial == 0) {
        fn_45b2b0(0, g_004b7a34);
    }

    fn_465640(device->backgroundMaterial, param2, a3, a4, a5);
}
