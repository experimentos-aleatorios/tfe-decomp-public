/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0047db20..0x0047dc10 (240 B, TU 48).
 * Initializes DirectSound secondary buffer for sound stream.
 * __fastcall(ecx=stream, edx=bufferBytes), 1 stack arg (param3).
 */
#include <string.h>

typedef struct WaveFormat {
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
} WaveFormat;

typedef struct BufferDesc {
    unsigned long dwSize;
    unsigned long dwFlags;
    unsigned long dwBufferBytes;
    unsigned long dwReserved;
    WaveFormat *lpwfxFormat;
} BufferDesc;

typedef struct Stream {
    unsigned long nSamplesPerSec;
    unsigned char pad04[8];
    unsigned short nBlockAlign;
    unsigned char pad0e[6];
    unsigned short nChannels;
    unsigned char pad16[6];
    unsigned long nAvgBytesPerSec;
    unsigned short wBitsPerSample;
    unsigned char pad22[0x1a];
    void *buffer;
} Stream;

typedef struct SoundVtbl {
    void *slots[3];
    long (__stdcall *createSoundBuffer)(void *self, BufferDesc *desc, void **out, void *unkOuter);
} SoundVtbl;

typedef struct Sound {
    SoundVtbl *vtbl;
} Sound;

extern Sound *g_0079eec0;
extern unsigned long g_00a7b3c0;
extern unsigned long g_00a7b3c4;
extern Stream *g_00a7b3c8;
extern unsigned long g_00a7b3d0;
extern int g_004c02d4;
extern int __cdecl fn_45b2b0(int code, const char *msg);
extern void __cdecl fn_45b3c0(const char *fmt, ...);
extern const char g_004c02f0[];
extern const char g_004c030c[];

typedef struct Locals {
    void *out;
    WaveFormat fmt;
    BufferDesc desc;
} Locals;

int __fastcall t_47db20(Stream *stream, unsigned long bufferBytes, unsigned long param3)
{
    Locals l;
    long hr;
    Sound *sound;

    g_00a7b3c0 = bufferBytes;

    l.fmt.wFormatTag = 1;
    l.fmt.nChannels = stream->nChannels;
    l.fmt.nSamplesPerSec = stream->nSamplesPerSec;
    l.fmt.nAvgBytesPerSec = stream->nAvgBytesPerSec;
    l.fmt.nBlockAlign = stream->nBlockAlign;
    l.fmt.wBitsPerSample = stream->wBitsPerSample;
    l.fmt.cbSize = 0x12;

    memset(&l.desc, 0, sizeof(l.desc));
    l.desc.dwBufferBytes = bufferBytes;
    l.desc.lpwfxFormat = &l.fmt;
    l.desc.dwSize = 0x14;
    l.desc.dwFlags = 0xe2;

    sound = g_0079eec0;
    hr = ((SoundVtbl *)sound->vtbl)->createSoundBuffer(sound, &l.desc, &l.out, 0);
    if (hr != 0) {
        fn_45b3c0(g_004c030c, hr);
        fn_45b2b0(0x11, g_004c02f0);
        return 0;
    }

    stream->buffer = l.out;
    g_00a7b3d0 = param3;
    g_00a7b3c8 = stream;
    g_00a7b3c4 = g_00a7b3c0 >> 1;
    g_004c02d4 = -1;
    return 1;
}
