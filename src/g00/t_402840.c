/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00402840..0x00402880 (TU 0, 54 B code / 64 B span)
 * - Semantics: Builds a path "%s%s" from a global prefix (or default g_004c62d4)
 *   and the __fastcall ecx argument, then calls fn_42d0b0 on the buffer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern const char *g_004b33d0;
extern const char g_004c62d4[];
extern const char g_004ad070[];

extern int __cdecl sprintf(char *buf, const char *fmt, ...);
extern void * __fastcall fn_42d0b0(const char *name, int *outSize);

void * __fastcall t_402840(const char *name)
{
    char buf[40];
    int outSize;
    const char *prefix;

    prefix = g_004b33d0;
    if (prefix == 0) {
        prefix = g_004c62d4;
    }
    sprintf(buf, g_004ad070, prefix, name);
    return fn_42d0b0(buf, &outSize);
}
