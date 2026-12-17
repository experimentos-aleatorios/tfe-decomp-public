/*
 * probes/r_46bbc0/READABLE.c -- Clean C reconstruction of 0x0046bbc0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046bbc0..0x0046bc29 (105 B code, 112 B span, TU 28/GAME).
 * - Semantics: Fastcall method (ECX=this, EDX=volume). If global audio gate
 *   g_0079eec0 is zero, returns 0. Reads AudioObj* at this+0x3C; if null returns 0.
 *   Calls stdcall vtable slot 15 (offset 0x3C): hr = obj->vtbl->setVolume(obj, volume).
 *   On success (hr==0) or DSERR_CONTROLUNAVAIL (0x8878001E), returns 1.
 *   Otherwise formats "SetVolume Error! (%X)" into a 256-byte stack buffer via
 *   fn_49c8f0 and reports it via fn_46b5a0, returning 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 112/112 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct AudioObjVtbl {
    void *slots[15];
    int (__stdcall *setVolume)(void *obj, int volume);
} AudioObjVtbl;

typedef struct AudioObj {
    AudioObjVtbl *vtbl;
} AudioObj;

typedef struct This {
    char pad0[0x3c];
    AudioObj *obj;
} This;

extern int g_0079eec0;
extern const char g_004b8120[];
extern int __cdecl fn_49c8f0(char *buf, const char *fmt, ...);
extern void __fastcall fn_46b5a0(char *msg);

int __fastcall t_46bbc0(This *self, int volume)
{
    char buf[256];
    AudioObj *obj;
    int hr;

    if (g_0079eec0 == 0)
        return 0;

    obj = self->obj;
    if (obj == 0)
        return 0;

    hr = obj->vtbl->setVolume(obj, volume);
    if (hr != 0 && hr != (int)0x8878001e) {
        fn_49c8f0(buf, g_004b8120, hr);
        fn_46b5a0(buf);
        return 0;
    }

    return 1;
}
