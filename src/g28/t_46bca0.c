/*
 * probes/r_46bca0/cand.c -- Clean C reconstruction of 0x0046bca0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046bca0 (TU 28, GAME region), 146 B code / 160 B span.
 * - Semantics: Sets pan on a sound object's DirectSound buffer. Guards on global
 *   init flag and debug trace gate, clamps pan to [-10000, 10000], calls the
 *   buffer vtable SetPan (slot +0x40). On failure, formats and reports an error.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_0079eec0;
extern int g_00a89300;
extern const char g_004b7eb4[];
extern const char g_004b814c[];
extern const char g_004b8160[];

extern int __cdecl fn_45b2b0(int level, const char *file, const char *func);
extern void __fastcall fn_46b5a0(const char *msg);
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);

typedef struct SoundBufVtbl {
    void *slots[16];
    int (__stdcall *SetPan)(void *self, int pan); /* +0x40 */
} SoundBufVtbl;

typedef struct SoundBuf {
    SoundBufVtbl *vtbl;
} SoundBuf;

typedef struct SoundObj {
    char pad0[0x3c];
    SoundBuf *buf; /* 0x3c */
} SoundObj;

void __fastcall t_46bca0(SoundObj *obj, int pan)
{
    char buf[256];
    int ok;

    if (!g_0079eec0)
        return;

    if (g_00a89300)
        ok = fn_45b2b0(8, g_004b7eb4, g_004b8160);
    else
        ok = 1;

    if (!ok)
        return;
    if (!obj)
        return;
    if (!obj->buf)
        return;

    if (pan < -10000)
        pan = -10000;
    if (pan > 10000)
        pan = 10000;

    {
        int hr = obj->buf->vtbl->SetPan(obj->buf, pan);
        if (hr != 0) {
            fn_49c8f0(buf, g_004b814c, hr);
            fn_46b5a0(buf);
        }
    }
}
