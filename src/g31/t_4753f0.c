/*
 * probes/r_4753f0/cand.c -- candidate
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004753f0 (TU 31, GAME). Exception handler / crash dump.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - BREAKTHROUGH: Use strcat/strcpy intrinsics for inline repnz scas + rep movs.
 * - Stack frame is 0x1100; after callee-saved pushes B = esp+0x0c. Offsets below are B-relative.
 */

#include <string.h>
#include <stdio.h>

#pragma intrinsic(memcpy, strcpy, strcat)

extern unsigned long g_005e8ee0;
extern char *g_00a81dbc;
extern char g_00a86020[];
extern int g_007a1238;
extern int g_007a123c;
extern int g_00a866d4;
extern void *g_00a81c6c;
extern int g_00a81d8c;
extern int g_00a81d84;
extern int g_00a81d74;
extern int g_00a81d5c;
extern int g_00a81d60;
extern int g_00a81d68;
extern int g_00a81d6c;
extern int g_00a81d70;
extern int g_00a81d64;

extern const char g_004b722c[];
extern const char g_004bd960[];
extern const char g_004bd974[];
extern const char g_004bd97c[];
extern const char g_004bd984[];
extern const char g_004bd98c[];
extern const char g_004bd994[];
extern const char g_004bd99c[];
extern const char g_004bd9a4[];
extern const char g_004bd9ac[];
extern const char g_004bd9b4[];
extern const char g_004bd9c8[];
extern const char g_004bda10[];
extern const char g_004bda28[];
extern const char g_004bda94[];
extern const char g_004bdaa4[];
extern const char g_004b9888[];

extern void __fastcall fn_45c480(void *this_ptr);
extern void __fastcall fn_45e7e0(void *this_ptr);
extern void __fastcall fn_46b280(void);
extern void __fastcall fn_4713e0(const char *caption, const char *text, unsigned int uType);
extern int __fastcall fn_475310(void *obj, char *dest);
extern int __fastcall fn_475c20(const void *baseAddress, unsigned int size);

void __fastcall t_4753f0(void)
{
    char buf[0x1100];

    if (g_005e8ee0 != 0) {
        unsigned long *p = (unsigned long *)g_005e8ee0;
        if (p[8] != 0)
            p[8] = 1;
        fn_45e7e0((void *)g_005e8ee0);
    }

    sprintf(buf + 0x500, (char *)g_004bdaa4, g_00a81d8c, g_00a81c6c);

    if (g_007a1238 != 0) {
        fn_475310(g_00a81c6c, buf + 0xd00);
        strcat(buf + 0x500, (char *)g_004bda94);
        strcat(buf + 0x500, buf + 0xd00);
        strcat(buf + 0x500, (char *)g_004b9888);
        if (*g_00a81dbc != 0)
            strcat(buf + 0x500, g_00a81dbc);
        strcat(buf + 0x500, (char *)g_004b722c);
    } else {
        if (g_00a866d4 != 0)
            strcat(buf + 0x500, (char *)g_004bda28);
        else
            strcat(buf + 0x500, (char *)g_004bda10);
    }

    if (g_007a1238 != 0) {
        sprintf(buf + 0x100, (char *)g_004bd9c8,
            g_00a81d70, g_00a81d64, g_00a81d6c,
            g_00a81d68, g_00a81d60, g_00a81d5c,
            g_00a81d74, g_00a81d84);
        strcat(buf + 0x100, (char *)g_004bd9b4);

        if (!fn_475c20((const void *)g_00a81d70, 1))
            strcat(buf + 0x100, (char *)g_004bd9ac);
        if (!fn_475c20((const void *)g_00a81d64, 1))
            strcat(buf + 0x100, (char *)g_004bd9a4);
        if (!fn_475c20((const void *)g_00a81d6c, 1))
            strcat(buf + 0x100, (char *)g_004bd99c);
        if (!fn_475c20((const void *)g_00a81d68, 1))
            strcat(buf + 0x100, (char *)g_004bd994);
        if (!fn_475c20((const void *)g_00a81d60, 1))
            strcat(buf + 0x100, (char *)g_004bd98c);
        if (!fn_475c20((const void *)g_00a81d5c, 1))
            strcat(buf + 0x100, (char *)g_004bd984);
        if (!fn_475c20((const void *)g_00a81d84, 1))
            strcat(buf + 0x100, (char *)g_004bd97c);
        if (!fn_475c20((const void *)g_00a81d74, 1))
            strcat(buf + 0x100, (char *)g_004bd974);

        strcat(buf + 0x500, buf + 0x100);
    }

    sprintf(buf, (char *)g_004bd960, g_00a86020);

    if (g_007a123c != 0) {
        ((void (__fastcall *)(char *, char *))g_007a123c)(buf + 0x500, buf);
        fn_45c480((void *)-1);
    } else {
        fn_46b280();
        fn_4713e0((const char *)(buf + 0x500), (const char *)buf, 0x2010);
        fn_45c480((void *)-1);
    }
}
