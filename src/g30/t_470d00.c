/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00470d00..0x00470e40 (316 B code / 320 B span, TU 30, GAME).
 * Semantics: Initializes the software render driver descriptor at 0x007a0860:
 * copies "without hardware acceleration" into the descriptor name buffer,
 * sets driver flags, and installs software renderer dispatch function pointers.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

#pragma intrinsic(strcpy)
extern char *__cdecl strcpy(char *, const char *);

typedef struct SoftRenderDriver {
    int enabled;               /* +0x000 (0x007a0860) */
    char name[0xe4];           /* +0x004 (0x007a0864) */
    int f_e8;                  /* +0x0e8 (0x007a0948) */
    int f_ec;                  /* +0x0ec (0x007a094c) */
    int f_f0;                  /* +0x0f0 (0x007a0950) */
    int f_f4;                  /* +0x0f4 (0x007a0954) */
    void (*fn_f8)(void);       /* +0x0f8 (0x007a0958) */
    void (*fn_fc)(void);       /* +0x0fc (0x007a095c) */
    void (*fn_100)(void);      /* +0x100 (0x007a0960) */
    void (*fn_104)(void);      /* +0x104 (0x007a0964) */
    void (*fn_108)(void);      /* +0x108 (0x007a0968) */
    void (*fn_10c)(void);      /* +0x10c (0x007a096c) */
    void (*fn_110)(void);      /* +0x110 (0x007a0970) */
    void (*fn_114)(void);      /* +0x114 (0x007a0974) */
    void (*fn_118)(void);      /* +0x118 (0x007a0978) */
    void (*fn_11c)(void);      /* +0x11c (0x007a097c) */
    void (*fn_120)(void);      /* +0x120 (0x007a0980) */
    void (*fn_124)(void);      /* +0x124 (0x007a0984) */
    void (*fn_128)(void);      /* +0x128 (0x007a0988) */
    void (*fn_12c)(void);      /* +0x12c (0x007a098c) */
    void (*fn_130)(void);      /* +0x130 (0x007a0990) */
    int f_134;                 /* +0x134 (0x007a0994) */
    void (*fn_138)(void);      /* +0x138 (0x007a0998) */
    void (*fn_13c)(void);      /* +0x13c (0x007a099c) */
    void (*fn_140)(void);      /* +0x140 (0x007a09a0) */
    void (*fn_144)(void);      /* +0x144 (0x007a09a4) */
    void (*fn_148)(void);      /* +0x148 (0x007a09a8) */
    void (*fn_14c)(void);      /* +0x14c (0x007a09ac) */
    void (*fn_150)(void);      /* +0x150 (0x007a09b0) */
    void (*fn_154)(void);      /* +0x154 (0x007a09b4) */
} SoftRenderDriver;

extern const char g_004b8cec[];
extern SoftRenderDriver g_007a0860;

extern void fn_4707c0(void);
extern void fn_458340(void);
extern void fn_00458340(void);
extern void fn_470850(void);
extern void fn_4709e0(void);
extern void fn_470930(void);
extern void fn_470940(void);
extern void fn_470a00(void);
extern void fn_470b60(void);
extern void fn_470b90(void);
extern void fn_470b10(void);
extern void fn_470af0(void);
extern void fn_470bf0(void);
extern void fn_470cb0(void);
extern void fn_481a50(void);
extern void fn_483550(void);
extern void fn_481c60(void);
extern void fn_482bf0(void);
extern void fn_481e10(void);
extern void fn_4820f0(void);
extern void fn_483600(void);
extern void fn_468e20(void);
extern void fn_469580(void);

void __fastcall t_470d00(void)
{
    g_007a0860.enabled = 1;
    strcpy(g_007a0860.name, g_004b8cec);
    g_007a0860.f_ec = 0;
    g_007a0860.f_e8 = 0;
    g_007a0860.f_f0 = 1;
    g_007a0860.f_f4 = 3;
    g_007a0860.fn_f8 = fn_4707c0;
    g_007a0860.fn_100 = fn_458340;
    g_007a0860.fn_104 = fn_470850;
    g_007a0860.fn_108 = fn_4709e0;
    g_007a0860.fn_10c = fn_470930;
    g_007a0860.fn_110 = fn_470940;
    g_007a0860.fn_114 = fn_470a00;
    g_007a0860.fn_118 = fn_470b60;
    g_007a0860.fn_11c = fn_470b90;
    g_007a0860.fn_120 = fn_470b10;
    g_007a0860.fn_124 = fn_470af0;
    g_007a0860.fn_128 = fn_470bf0;
    g_007a0860.fn_12c = fn_470cb0;
    g_007a0860.fn_fc = fn_00458340;
    g_007a0860.fn_130 = fn_481a50;
    g_007a0860.f_134 = 0;
    g_007a0860.fn_138 = fn_483550;
    g_007a0860.fn_13c = fn_481c60;
    g_007a0860.fn_140 = fn_482bf0;
    g_007a0860.fn_144 = fn_481e10;
    g_007a0860.fn_148 = fn_4820f0;
    g_007a0860.fn_14c = fn_483600;
    g_007a0860.fn_150 = fn_468e20;
    g_007a0860.fn_154 = fn_469580;
}
