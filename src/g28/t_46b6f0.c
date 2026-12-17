/*
 * probes/r_46b6f0/READABLE.c -- Clean C reconstruction of 0x0046b6f0 (525 B code / 528 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b6f0..0x0046b900 (TU 28, GAME), exported as t_46b6f0.
 * - Semantics: Initializes DirectSound primary buffer and global audio state:
 *     * Early-returns 0 if g_00a86130 is NULL.
 *     * If g_00a866d4 is 0, reads WIN.INI [LIBSYS] Sound (default "TRUE") into
 *       g_0079edc0 via GetProfileStringA and returns 0 if it equals "FALSE".
 *     * Calls fn_46b650() to create the DirectSound object; on failure clears
 *       g_0079eec0, logs "Cannot initialize sound system" via fn_45b3c0, returns 0.
 *     * Calls fn_46b5b0(), creates primary DSBUFFERDESC buffer into g_00a846e0,
 *       and plays it looping (flags=1). On either failure, formats error into a
 *       scoped 256-byte stack buffer with fn_49c8f0, logs via fn_46b5a0, returns 0.
 *     * Allocates a 0x4c-byte SoundObj into g_00a864a8 via fn_45ec00, configures a
 *       22050 Hz 16-bit stereo PCM WAVEFORMATEX, populates SoundObj fields, and
 *       calls SetFormat; logs if hr != 0 && hr != 0x88780046. Clears g_0079eec4
 *       and returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 528/528 B span, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify --plant PLANT OK.
 */
#include <windows.h>
#include <string.h>

typedef struct IDirectSoundVtbl {
    void *pad[3];
    int (__stdcall *CreateSoundBuffer)(void *self, void *desc, void **buf, void *unk);
} IDirectSoundVtbl;

typedef struct IDirectSoundLike {
    IDirectSoundVtbl *vtbl;
} IDirectSoundLike;

typedef struct IDirectSoundBufferVtbl {
    void *pad[12];
    int (__stdcall *Play)(void *self, int res1, int res2, int flags);
    void *pad1;
    int (__stdcall *SetFormat)(void *self, void *wfx);
} IDirectSoundBufferVtbl;

typedef struct IDirectSoundBufferLike {
    IDirectSoundBufferVtbl *vtbl;
} IDirectSoundBufferLike;

typedef struct DSBufferDesc {
    unsigned int dwSize;
    unsigned int dwFlags;
    unsigned int dwBufferBytes;
    unsigned int dwReserved;
    void *lpwfxFormat;
} DSBufferDesc;

typedef struct SoundObj {
    unsigned int field_00;
    unsigned int field_04;
    unsigned int field_08;
    unsigned int field_0c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned int field_18;
    unsigned int field_1c;
    unsigned int field_20;
    unsigned int field_24;
    unsigned int field_28;
    unsigned int field_2c;
    unsigned int field_30;
    unsigned int field_34;
    unsigned int field_38;
    IDirectSoundBufferLike *field_3c;
    unsigned int field_40;
    unsigned int field_44;
    unsigned int field_48;
} SoundObj;

extern void *g_00a86130;
extern int g_00a866d4;
extern char g_0079edc0[];
extern IDirectSoundLike *g_0079eec0;
extern IDirectSoundBufferLike *g_00a846e0;
extern SoundObj *g_00a864a8;
extern int g_0079eec4;

extern const char g_004b6a48[];
extern const char g_004b7fbc[];
extern const char g_004b7fd8[];
extern const char g_004b7ff4[];
extern const char g_004b8014[];
extern const char g_004b8034[];
extern const char g_004b803c[];
extern const char g_004b8044[];

extern int __fastcall fn_46b650(void);
extern void __fastcall fn_46b5b0(void);
extern void __cdecl fn_45b3c0(const char *fmt, ...);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);
extern void __fastcall fn_46b5a0(const char *msg);
extern SoundObj *__fastcall fn_45ec00(int size);

int __fastcall t_46b6f0(void)
{
    DSBufferDesc dsbdesc;
    WAVEFORMATEX wfx;
    int hr;
    SoundObj *obj;

    if (g_00a86130 == 0)
        return 0;

    if (g_00a866d4 == 0) {
        GetProfileStringA(g_004b6a48, g_004b803c, g_004b8044, g_0079edc0, 256);
        if (strcmp(g_0079edc0, g_004b8034) == 0)
            return 0;
    }

    if (fn_46b650() == 0) {
        g_0079eec0 = 0;
        fn_45b3c0(g_004b8014);
        return 0;
    }

    fn_46b5b0();

    memset(&dsbdesc, 0, sizeof(dsbdesc));
    dsbdesc.dwSize = sizeof(dsbdesc);
    dsbdesc.dwFlags = 1;

    hr = g_0079eec0->vtbl->CreateSoundBuffer(g_0079eec0, &dsbdesc, (void **)&g_00a846e0, 0);
    if (hr != 0) {
        char buf[256];
        fn_49c8f0(buf, g_004b7ff4, hr);
        fn_46b5a0(buf);
        return 0;
    }

    hr = g_00a846e0->vtbl->Play(g_00a846e0, 0, 0, 1);
    if (hr != 0) {
        char buf[256];
        fn_49c8f0(buf, g_004b7fd8, hr);
        fn_46b5a0(buf);
        return 0;
    }

    obj = fn_45ec00(0x4c);
    g_00a864a8 = obj;

    wfx.wFormatTag = 1;
    wfx.nChannels = 2;
    wfx.nSamplesPerSec = 22050;
    wfx.nBlockAlign = 4;
    wfx.wBitsPerSample = 16;
    wfx.nAvgBytesPerSec = 88200;
    wfx.cbSize = 0;

    obj->field_14 = 2;
    obj->field_00 = (unsigned short)wfx.nSamplesPerSec;
    obj->field_0c = wfx.nBlockAlign;
    obj->field_20 = wfx.wBitsPerSample;
    obj->field_1c = wfx.nAvgBytesPerSec;
    obj->field_3c = g_00a846e0;
    obj->field_34 = obj->field_00;
    obj->field_38 = 0;

    hr = g_00a846e0->vtbl->SetFormat(g_00a846e0, &wfx);
    if (hr != 0 && hr != (int)0x88780046) {
        fn_46b5a0(g_004b7fbc);
    }

    g_0079eec4 = 0;
    return 1;
}
