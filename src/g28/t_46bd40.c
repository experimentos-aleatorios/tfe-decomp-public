/*
 * probes/r_46bd40/READABLE.c -- Clean C reconstruction of 0x0046bd40
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046bd40 (TU 28, GAME), 89 B code / 96 B span.
 * - Semantics: If global sound is enabled (g_0079eec0) and this->snd exists,
 *   calls sound buffer vtable slot 12 (Play) via __stdcall with args
 *   (snd, 0, 0, 1) when flag==0, else (snd, 0, 0, 0). On nonzero HRESULT,
 *   formats "PlaySound Error! (%X)" into a 256-byte stack buffer and reports
 *   it via fn_46b5a0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 96/96 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

extern int g_0079eec0;
extern const char g_004b8174[];
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);
extern void __fastcall fn_46b5a0(char *msg);

typedef struct SoundObj {
    void (**vtable)(void);
} SoundObj;

typedef struct ThisObj {
    char pad[0x3c];
    SoundObj *snd;
} ThisObj;

void __fastcall t_46bd40(ThisObj *self, int flag)
{
    char buf[256];
    SoundObj *snd;

    if (g_0079eec0 == 0)
        return;

    snd = self->snd;
    if (snd == 0)
        return;

    {
        int hr;
        if (flag == 0)
            hr = ((int (__stdcall *)(SoundObj *, int, int, int))snd->vtable[12])(snd, 0, 0, 1);
        else
            hr = ((int (__stdcall *)(SoundObj *, int, int, int))snd->vtable[12])(snd, 0, 0, 0);

        if (hr != 0) {
            fn_49c8f0(buf, g_004b8174, hr);
            fn_46b5a0(buf);
        }
    }
}
