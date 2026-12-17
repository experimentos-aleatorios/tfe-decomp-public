/*
 * src/g27/t_45bb10.c -- Clean C reconstruction of 0x0045bb10..0x0045c040 (TU 27, GAME)
 *
 * PORT NOTES:
 * - Two contiguous routines from TU 27 packed in one 1,328-byte span:
 *   1) t_45bb10 (0x0045bb10..0x0045bc90, 374 B code / 384 B span):
 *      Parses a command text line via fn_45b650(), applying (a, b) via fn_45ba80()
 *      and updating the global path buffer g_00a864b0 (joining with '>' unless
 *      g_00a866b0 == 0xffff or the input begins with '>'). Always returns 1.
 *   2) t_45bc90 (0x0045bc90..0x0045c040, 932 B code / 944 B span):
 *      Normalizes an incoming path via fn_471170(), splits off any trailing
 *      component after ':', looks up the prefix in the 40-entry path table
 *      g_00a86858 to format a device name, appends the suffix after ':>',
 *      converts backslashes to '>', calls fn_45c270(), and writes back to dst.
 * - Multi-function TU requirement (MSVC 5.0 SP3 C2.EXE 11.00.7022):
 *   In C2.EXE, dop2 sets ds:0x491068 (fpo_locals_use_esp) during emit of an FPO
 *   function (t_45bb10) and does not reset it before Pass 35/36 of the next
 *   function in the same TU (t_45bc90). With ds:0x491068 == 1, Pass 35 cross-jump
 *   (0x446590) accurately prices the [esp+disp] SIB byte (+1 B: 20 B -> 21 B > 20 B)
 *   on the shared sprintf(buf1, fmt, id2) tail in cases 1/10/20/30, matching PC.EXE
 *   with 0 differing bytes across both functions.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern const char g_004ae96c[];
extern const char g_004b68e8[];
extern char g_00a864b0[];
extern int g_00a866b0;

extern char *__cdecl strcpy(char *dst, const char *src);
extern int __cdecl sprintf(char *dst, const char *fmt, ...);

extern int __fastcall fn_45b650(char *text, int *a, int *b, char *name);
extern void __fastcall fn_45ba80(int a, int b);
extern void __fastcall fn_471170(char *text);

int __fastcall t_45bb10(const char *text)
{
    int a;
    int b;
    char buf1[256];
    char buf2[256];

    strcpy(buf1, text);

    if (fn_45b650(buf1, &a, &b, buf2)) {
        fn_45ba80(a & 0xffff, b & 0xffff);
        strcpy(g_00a864b0, buf2);
        return 1;
    }

    if (buf1[0] != '>') {
        fn_471170(buf1);
        strcpy(buf2, g_00a864b0);

        if (g_00a866b0 != 0xffff) {
            sprintf(g_00a864b0, g_004b68e8, buf2, '>', buf1);
            return 1;
        }
        sprintf(g_00a864b0, g_004ae96c, buf1);
        return 1;
    }

    g_00a864b0[0] = '\0';
    fn_471170(buf1);
    strcpy(g_00a864b0, buf1);
    return 1;
}

typedef struct PathEntry {
    char name[256];
    int id1;
    int id2;
    int used;
    int reserved;
} PathEntry;

extern PathEntry g_00a86858[40];

extern const char g_004b686c[];
extern const char g_004b687c[];
extern const char g_004b688c[];
extern const char g_004b6898[];
extern const char g_004b68a4[];
extern const char g_004b68b0[];
extern const char g_004b68f0[];
extern const char g_004b68fc[];
extern const char g_004b6908[];
extern const char g_004b6910[];
extern const char g_004b6918[];
extern const char g_004b6924[];

extern void __fastcall fn_45c270(char *s);

void __fastcall t_45bc90(char *dst)
{
    char buf3[256];
    char buf2[256];
    char buf1[256];
    char *p;
    unsigned short i;
    unsigned short n;

    strcpy(buf2, dst);
    fn_471170(buf2);

    p = buf2;
    while (*p != ':' && *p != '\0') {
        p++;
    }

    if (*p == ':') {
        strcpy(buf3, p + 1);
        p[1] = '\0';
        memcpy(buf1, g_004b6924, 8);

        for (n = 0; n < 40; n++) {
            if (g_00a86858[n].used == 1 && strcmp(g_00a86858[n].name, buf2) == 0) {
                int id2 = g_00a86858[n].id2;
                switch (g_00a86858[n].id1) {
                case 1:
                    sprintf(buf1, g_004b6918, id2);
                    break;
                case 10:
                    sprintf(buf1, g_004b6910, id2);
                    break;
                case 20:
                    sprintf(buf1, g_004b6908, id2);
                    break;
                case 30:
                    sprintf(buf1, g_004b68fc, id2);
                    break;
                case 31:
                    memcpy(buf1, g_004b68b0, 11);
                    break;
                case 35:
                    memcpy(buf1, g_004b68a4, 12);
                    break;
                case 36:
                    memcpy(buf1, g_004b686c, 13);
                    break;
                case 32:
                    memcpy(buf1, g_004b6898, 12);
                    break;
                case 33:
                    memcpy(buf1, g_004b688c, 11);
                    break;
                case 34:
                    memcpy(buf1, g_004b687c, 13);
                    break;
                }
            }
        }

        if (*buf3 != '\0') {
            sprintf(buf2, g_004b68f0, buf1, ':', '>', buf3);
        } else {
            strcpy(buf2, buf1);
        }
    }

    for (i = 0; buf2[i] != '\0'; i++) {
        if (buf2[i] == '\\') {
            buf2[i] = '>';
        }
    }
    if (buf2[i - 1] == '>') {
        buf2[i - 1] = '\0';
    }

    fn_45c270(buf2);
    strcpy(dst, buf2);
}
