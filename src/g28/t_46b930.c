/* PORT NOTES: r_46b930 - DirectSound buffer create / lock / unlock helper.
   __fastcall(self, flag).  Builds a DSBUFFERDESC from a PCM WAVEFORMATEX taken
   from the SoundObj, creates the buffer, copies the sample data while locked,
   unlocks, releases the old buffer and bumps the live-buffer counter. */
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#pragma intrinsic(memcpy)

typedef struct IDirectSound IDirectSound;
typedef struct IDirectSoundBuffer IDirectSoundBuffer;

typedef struct IDirectSoundVtbl {
    long (__stdcall *QueryInterface)(IDirectSound *, const void *, void **);
    unsigned long (__stdcall *AddRef)(IDirectSound *);
    unsigned long (__stdcall *Release)(IDirectSound *);
    long (__stdcall *CreateSoundBuffer)(IDirectSound *, void *, IDirectSoundBuffer **, void *);
} IDirectSoundVtbl;
struct IDirectSound { IDirectSoundVtbl *vtbl; };

typedef struct IDirectSoundBufferVtbl {
    long (__stdcall *QueryInterface)(IDirectSoundBuffer *, const void *, void **);
    unsigned long (__stdcall *AddRef)(IDirectSoundBuffer *);
    unsigned long (__stdcall *Release)(IDirectSoundBuffer *);
    long (__stdcall *GetCaps)(IDirectSoundBuffer *, void *);
    void *m10;
    void *m14;
    void *m18;
    void *m1c;
    void *m20;
    void *m24;
    void *m28;
    long (__stdcall *Lock)(IDirectSoundBuffer *, unsigned long, unsigned long, void **, unsigned long *, void **, unsigned long *, unsigned long);
    void *m30;
    void *m34;
    void *m38;
    void *m3c;
    void *m40;
    void *m44;
    void *m48;
    long (__stdcall *Unlock)(IDirectSoundBuffer *, void *, unsigned long, void *, unsigned long);
} IDirectSoundBufferVtbl;
struct IDirectSoundBuffer { IDirectSoundBufferVtbl *vtbl; };

typedef struct SoundObj {
    unsigned int field_00;
    unsigned int field_04;
    unsigned int field_08;
    unsigned short field_0c;
    unsigned short pad_0e;
    unsigned int field_10;
    unsigned short field_14;
    unsigned short pad_16;
    unsigned int field_18;
    unsigned int field_1c;
    unsigned short field_20;
    unsigned short pad_22;
    void *field_24;
    void *field_28;
    unsigned int field_2c;
    unsigned int field_30;
    unsigned int field_34;
    unsigned int field_38;
    IDirectSoundBuffer *field_3c;
    unsigned int field_40;
    unsigned int field_44;
    unsigned int field_48;
} SoundObj;

typedef struct DSBufferDesc {
    unsigned long dwSize;
    unsigned long dwFlags;
    unsigned long dwBufferBytes;
    unsigned long dwReserved;
    void *lpwfxFormat;
} DSBufferDesc;

typedef struct WavFormat {
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
} WavFormat;

extern unsigned int g_00546b54;
extern IDirectSound *g_0079eec0;
extern int g_0079eec4;
extern char g_004b804c[], g_004b8064[], g_004b807c[], g_004b809c[], g_004b80ac[];
extern char g_004b80bc[], g_004b80d0[], g_004b80e4[], g_004b80f8[], g_004b810c[];
extern void __cdecl fn_45b3c0(const char *fmt, ...);
extern void __fastcall fn_45ee00(void *self);
extern void __fastcall fn_46b5a0(char *msg);

SoundObj *__fastcall t_46b930(SoundObj *self, int flag)
{
    IDirectSound *ds;
    void *audioPtr1;
    void *audioPtr2;
    IDirectSoundBuffer *buf;
    unsigned long audioBytes1;
    unsigned long audioBytes2;
    DSBufferDesc desc;
    WavFormat wfx;
    unsigned long caps[5];
    long hr;

    ds = g_0079eec0;
    audioPtr1 = 0;
    audioPtr2 = 0;
    if (ds == 0) return 0;
    if (self == 0) return 0;

    wfx.wFormatTag = 1;
    wfx.nChannels = self->field_14;
    wfx.nSamplesPerSec = self->field_00;
    wfx.nAvgBytesPerSec = self->field_1c;
    wfx.nBlockAlign = self->field_0c;
    wfx.wBitsPerSample = self->field_20;
    wfx.cbSize = 0x12;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = 0x14;
    desc.dwFlags = ((flag == 4) ? 2 : 10) | 0xe0;
    desc.dwBufferBytes = self->field_04;
    desc.lpwfxFormat = &wfx;

    hr = ds->vtbl->CreateSoundBuffer(ds, &desc, &buf, 0);
    if (hr != 0) {
        switch (hr) {
        case 0x80004001: fn_45b3c0(g_004b810c); break;
        case 0x80040110: fn_45b3c0(g_004b80f8); break;
        case 0x8007000E: fn_45b3c0(g_004b80e4); break;
        case 0x80070057: fn_45b3c0(g_004b80d0); break;
        case 0x8878000A: fn_45b3c0(g_004b809c); break;
        case 0x88780064: fn_45b3c0(g_004b80ac); break;
        case 0x887800AA: fn_45b3c0(g_004b80bc); break;
        }
        { char errBuf[0x100]; sprintf(errBuf, g_004b807c, hr); fn_46b5a0(errBuf); }
        return 0;
    }

    caps[0] = 0x14;
    buf->vtbl->GetCaps(buf, caps);
    if (caps[1] & 8) {
        self->field_44 = 8;
        g_00546b54 += self->field_04;
    }
    if (self->field_24 != 0) {
        hr = buf->vtbl->Lock(buf, 0, self->field_04, &audioPtr1, &audioBytes1, &audioPtr2, &audioBytes2, 0);
        if (hr != 0) {
            { char errBuf[0x100]; sprintf(errBuf, g_004b8064, hr); fn_46b5a0(errBuf); }
            return 0;
        }
        memcpy(audioPtr1, self->field_24, self->field_04);
        hr = buf->vtbl->Unlock(buf, audioPtr1, audioBytes1, 0, 0);
        if (hr != 0) {
            { char errBuf[0x100]; sprintf(errBuf, g_004b804c, hr); fn_46b5a0(errBuf); }
            return 0;
        }
    }
    audioPtr1 = 0;
    if (self->field_28 != 0) fn_45ee00(self->field_28);
    self->field_28 = 0;
    self->field_24 = 0;
    self->field_3c = buf;
    g_0079eec4++;
    return self;
}
