/*
 * probes/r_42afe0/READABLE.c -- Clean C reconstruction of 0x0042afe0 (133 B code / 144 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042afe0; clears a pending single-character token, clears
 *   '-' or '.' markers in a table of records, and clears one flag in each active
 *   node pointer.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: built 144 B, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct Rec {
    unsigned short marker;
    unsigned char pad[0x46];
} Rec; /* sizeof == 0x48 */

typedef struct Node {
    unsigned char pad[0x250];
    unsigned int flags;
} Node;

extern unsigned short *g_004c63ec;
extern short g_00a37cd6;
extern void __fastcall fn_42e5f0(int a, int b);

extern Rec *g_00a366ac;
extern int g_00a366a8;

extern Node *g_00a30b5c[40];

void __fastcall t_42afe0(void)
{
    if (g_004c63ec) {
        if (*g_004c63ec == '.') {
            *g_004c63ec = 0;
            g_004c63ec = 0;
            fn_42e5f0(0, g_00a37cd6);
        }
    }

    if (g_00a366ac) {
        int i = 0;
        Rec *p = g_00a366ac;
        while (i < g_00a366a8) {
            if (p->marker == '-' || p->marker == '.') {
                p->marker = 0;
            }
            i++;
            p++;
        }
    }

    {
        int i;
        for (i = 0; i < 40; i++) {
            Node *n = g_00a30b5c[i];
            if (n) {
                n->flags &= 0xfeffffff;
            }
        }
    }
}
