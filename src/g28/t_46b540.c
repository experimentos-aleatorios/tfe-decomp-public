/*
 * probes/r_46b540/READABLE.c -- Clean C reconstruction of 0x0046b540
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b540..0x0046b5a0 (TU 28, 83 B code / 96 B span).
 * - Semantics: Sets sound volume on an object if the sound system is active
 *   and a debug/check call passes. Skips if the volume is unchanged, the
 *   object is NULL, or applying the volume fails.
 * - Inputs: ecx = sound object pointer, edx = volume value.
 * - Globals: g_00a8673c (sound system active flag), g_00a89300 (debug flag).
 * - Callees: fn_45b2b0 (debug/log check), fn_46bbc0 (apply volume).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct SoundObj {
    char pad[0x38];
    int volume; /* +0x38 */
} SoundObj;

extern int g_00a8673c;
extern int g_00a89300;
extern const char g_004b7eb4[];
extern const char g_004b7f7c[];

extern int __cdecl fn_45b2b0(int a, const char *b, const char *c);
extern int __fastcall fn_46bbc0(SoundObj *obj, int volume);

void __fastcall t_46b540(SoundObj *obj, int volume)
{
    int ok;

    if (g_00a8673c == 0)
        return;

    if (g_00a89300 != 0)
        ok = fn_45b2b0(8, g_004b7eb4, g_004b7f7c);
    else
        ok = 1;

    if (ok == 0)
        return;
    if (obj == 0)
        return;
    if (obj->volume == volume)
        return;
    if (fn_46bbc0(obj, volume) == 0)
        return;

    obj->volume = volume;
}
