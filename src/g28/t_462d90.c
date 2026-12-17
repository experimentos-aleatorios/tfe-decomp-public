/*
 * probes/r_462d90/READABLE.c -- Clean C reconstruction of 0x00462d90
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00462d90..0x00462dca (58 B code / 64 B span, TU 28).
 * - Semantics: Sets a DirectDraw color key on a surface. Builds an 8-byte
 *   DDCOLORKEY-like pair (low=high=key) on the stack, calls the COM vtable
 *   method at offset 0x74 on this->field_14. On failure (HRESULT != 0),
 *   formats the HRESULT via fn_471770 and logs ": Cannot set colorkey (%s)"
 *   through fn_45b2b0 with severity 7.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 64/64 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   PLANT OK.
 */

typedef struct Obj14Vtbl {
    void *pad[29]; /* 0x00..0x73 */
    long (__stdcall *SetColorKey)(void *self, unsigned long flags, void *key);
} Obj14Vtbl;

typedef struct Obj14 {
    Obj14Vtbl *vtbl;
} Obj14;

typedef struct Obj {
    char pad[0x14];
    Obj14 *field_14;
} Obj;

typedef struct ColorKey {
    unsigned long low;
    unsigned long high;
} ColorKey;

extern const char * __fastcall fn_471770(long hr);
extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern const char g_004b7118[];

void __fastcall t_462d90(Obj *self, unsigned long key)
{
    ColorKey ck;
    long hr;

    ck.low = key;
    ck.high = key;
    hr = self->field_14->vtbl->SetColorKey(self->field_14, 8, &ck);
    if (hr != 0) {
        fn_45b2b0(7, g_004b7118, fn_471770(hr));
    }
}
