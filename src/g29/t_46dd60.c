/*
 * probes/r_46dd60/READABLE.c -- Clean C reconstruction of 0x0046dd60..0x0046de30 (195 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0046dd60..0x0046de30 (195 B code / 208 B span, merged census rows
 *   0x0046dd60 [176 B] + 0x0046de10 [32 B], TU 29, GAME).
 * - Semantics: Reads a 2-byte header into g_00a8428c and a 48-byte packed record into a
 *   stack buffer from file handle fd via fn_45b140, then unpacks its fields into globals
 *   g_00a844a0..g_00a844dc.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 208/208 B merged span (195 B code), 0 differing bytes, 17/17 relocs exact,
 *   lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Raw46dd60 {
    unsigned short f00;
    unsigned short pad02;
    int f04;
    unsigned short f08;
    short f0a;
    short f0c;
    short f0e;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    unsigned short f24;
    unsigned short pad26;
    short f28;
    short pad2a;
    int f2c;
} Raw46dd60;

extern short g_00a8428c;
extern int g_00a844a0;
extern int g_00a844a4;
extern int g_00a844a8;
extern int g_00a844ac;
extern int g_00a844b0;
extern int g_00a844b4;
extern int g_00a844b8;
extern int g_00a844bc;
extern int g_00a844c0;
extern int g_00a844c4;
extern int g_00a844c8;
extern int g_00a844cc;
extern int g_00a844d0;
extern int g_00a844dc;

extern void __fastcall fn_45b140(int fd, void *buf, int len);

void __fastcall t_46dd60(short fd)
{
    Raw46dd60 buf;

    fn_45b140(fd, &g_00a8428c, 2);
    fn_45b140(fd, &buf, sizeof(buf));

    g_00a844a0 = buf.f00;
    g_00a844a4 = buf.f04;
    g_00a844a8 = buf.f08;
    g_00a844ac = buf.f0a;
    g_00a844b0 = buf.f0c;
    g_00a844b4 = buf.f0e;
    g_00a844b8 = buf.f10;
    g_00a844bc = buf.f14;
    g_00a844c0 = buf.f18;
    g_00a844c4 = buf.f1c;
    g_00a844c8 = buf.f20;
    g_00a844cc = buf.f24;
    g_00a844d0 = buf.f28;
    g_00a844dc = buf.f2c;
}
