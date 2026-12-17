/*
 * probes/r_46b3c0/READABLE.c -- Clean C reconstruction of 0x0046b3c0 (128 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b3c0..0x0046b440 (TU 28, GAME).
 * - Semantics: Play a sound if audio is enabled and sound object is valid.
 *   Checks global enable flag (g_00a8673c) and optional debug gate (g_00a89300)
 *   which triggers a warning via fn_45b2b0. Validates sound object has a loaded
 *   buffer (offset 0x3c), resets it via fn_46b440, sets field_40, then starts
 *   playback via fn_46bc30 and fn_46bd40.
 * - Calling convention: __fastcall (ecx=sound, edx=param, stack=arg4).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant -> PLANT OK.
 */

typedef struct Sound {
    void *field_00;
    unsigned char pad04[0x38];
    void *buffer;       /* +0x3c */
    int field_40;       /* +0x40 */
} Sound;

extern int g_00a8673c;
extern int g_00a89300;

extern const char g_004b7eb4[];
extern const char g_004b7f08[];
extern const char g_004b7f3c[];

extern int __cdecl fn_45b2b0(int code, const char *msg, ...);
extern void __fastcall fn_46b440(Sound *sound, int param);
extern void __fastcall fn_46bc30(Sound *sound, void *param);
extern void __fastcall fn_46bd40(Sound *sound, int param);

void __fastcall t_46b3c0(Sound *sound, void *param, int arg4)
{
    void *p;
    int ok;

    if (g_00a8673c == 0)
        return;

    if (g_00a89300 != 0) {
        ok = fn_45b2b0(8, g_004b7eb4, g_004b7f3c);
    } else {
        ok = 1;
    }

    if (ok == 0)
        return;
    if (sound == 0)
        return;

    if (sound->buffer == 0)
        fn_45b2b0(0x13, g_004b7f08);

    fn_46b440(sound, 0);

    if (param == 0)
        p = sound->field_00;
    else
        p = param;

    sound->field_40 = arg4;
    fn_46bc30(sound, p);
    fn_46bd40(sound, arg4);
}
