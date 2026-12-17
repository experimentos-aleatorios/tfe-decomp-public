/*
 * probes/r_46b5b0/cand.c -- Clean C reconstruction of 0x0046b5b0 (105 B code / 112 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046b5b0..0x0046b620 (TU 28, GAME).
 * - Semantics: Calls IDirectDraw vtable method at offset 0x18 (SetCooperativeLevel)
 *   on g_0079eec0 with (g_00a86130, g_00a866dc ? 1 : 3). On failure, formats
 *   error string into 256-byte stack buffer via sprintf and reports via fn_46b5a0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_0079eec0;
extern void *g_00a86130;
extern int g_00a866dc;
extern char g_004b7f90[];

extern void __fastcall fn_46b5a0(int a);

int __cdecl sprintf(char *buf, const char *fmt, ...);

int __fastcall t_46b5b0(void)
{
    int hr;
    int flags;
    char buf[256];

    if (g_0079eec0 == 0) {
        return 0;
    }

    if (g_00a866dc != 0) {
        flags = 1;
    } else {
        flags = 3;
    }

    hr = (*(int (__stdcall **)(int, void *, int))(*(int *)g_0079eec0 + 0x18))(g_0079eec0, g_00a86130, flags);
    if (hr != 0) {
        sprintf(buf, g_004b7f90, hr);
        fn_46b5a0((int)buf);
        return 0;
    }

    return 1;
}
