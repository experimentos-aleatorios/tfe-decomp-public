/*
 * src/g00/t_406020.c -- Clean C reconstruction of 0x00406020 (123 B code / 128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00406020..0x004060a0 (TU 0, GAME). 7 direct callers.
 * - Semantics: Given index x in ECX, calls fn_457eb0(x); looks up a string table entry
 *   at g_004ae4a0[x] (stride 8 bytes: char * + int), copies that string into a 0x80-byte
 *   stack buffer, appends ".AVI" (g_004ae604), then calls fn_45a250(buf). Returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

#include <string.h>

typedef struct TableEntry {
    char *s;
    int pad;
} TableEntry;

extern TableEntry g_004ae4a0[];
extern const char g_004ae604[]; /* ".AVI" */
extern void __fastcall fn_457eb0(int x);
extern void __fastcall fn_45a250(char *buf);

unsigned char __fastcall t_406020(int x)
{
    char buf[0x80];
    fn_457eb0(x);
    strcpy(buf, g_004ae4a0[x].s);
    strcat(buf, g_004ae604);
    fn_45a250(buf);
    return 1;
}
