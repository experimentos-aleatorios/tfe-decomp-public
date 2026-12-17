/*
 * probes/r_485540/READABLE.c -- Clean C reconstruction of 0x00485540
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00485540 (TU 83, GAME region), 45 B code / 48 B span.
 * - Semantics: Calls vtable slot 3 on `this` to fill a 0xC8-byte stack buffer,
 *   then passes (g_004c3508, g_004c19a0, &buf) to fn_49d970.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant OK.
 */

typedef struct T485540Obj {
    void (__fastcall **vt)(struct T485540Obj *self, void *buf);
} T485540Obj;

extern void __cdecl fn_49d970(const void *stream, const char *fmt, void *arg);
extern unsigned char _iob[];
extern const char g_004c19a0[];

void __fastcall t_485540(T485540Obj *self)
{
    unsigned char buf[0xC8];
    self->vt[3](self, buf);
    fn_49d970(&_iob[0x40], g_004c19a0, buf);
}
