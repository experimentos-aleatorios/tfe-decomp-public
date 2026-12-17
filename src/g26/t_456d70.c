/*
 * probes/r_456d70/READABLE.c -- Clean C reconstruction of 0x00456d70 (813 B code / 816 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00456d70..0x004570a0 (TU 26, GAME, __fastcall).
 * - Semantics: Draws a linked list of PSX-style display primitives rooted at *p.
 *   If g_00510588 is set, clears it and resets g_005d9410 = g_00546c50.
 *   Otherwise, if g_005ea754->mode != 1, walks the linked list until sentinel
 *   0x00ffffff, dispatching 4-byte-aligned nodes by (code & ~3) via switch:
 *   poly/sprite primitives call fn_45fa00, 0x80 updates tpage/texture globals,
 *   and unknown codes log "DrawPrim bad prim" via fn_45b2b0. Afterwards invokes
 *   g_005ea754->fn10c(), fn_455030(*p, 0), g_005ea754->fn110(), and sets g_005d9410.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 816/816 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

typedef struct DrTpage {
    unsigned int tpage : 5;
} DrTpage;

typedef struct Renderer456d70 {
    int mode;
    char pad4[0x108];
    void (__fastcall *fn10c)(void);
    void (__fastcall *fn110)(void);
} Renderer456d70;

extern int g_00510588;
extern Renderer456d70 *g_005ea754;
extern void *g_005d9410;
extern char g_00546c50[];
extern unsigned int g_004c68cc;
extern unsigned int g_0051057c;
extern unsigned int g_00510580;
extern unsigned int g_004b5c80;
extern unsigned int g_004b5c84;
extern const char g_004b5ce4[];

extern void __fastcall fn_455030(unsigned int node, unsigned int arg);
extern void __cdecl fn_45b2b0(int level, const char *fmt, ...);
extern void __fastcall fn_45fa00(
    unsigned int tpage, unsigned int clut, unsigned int semi,
    int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3);

void __fastcall t_456d70(unsigned int *p)
{
    unsigned int cur;
    unsigned char *prim;
    unsigned int code;

    if (g_00510588 == 0) {
        if (g_005ea754->mode != 1) {
            cur = *p;
            while (cur != 0x00ffffffu) {
                if ((cur & 3u) == 0) {
                    prim = (unsigned char *)cur;
                    code = prim[7];
                    switch (code & 0xfffffffcu) {
                        case 0x20:
                            break;
                        case 0x24:
                            fn_45fa00(
                                *(unsigned short *)(prim + 0x16),
                                *(unsigned short *)(prim + 0x0e),
                                code & 2u,
                                prim[0x0c], prim[0x0d],
                                prim[0x14], prim[0x15],
                                prim[0x1c], prim[0x1d],
                                -1, -1);
                            break;
                        case 0x28:
                            break;
                        case 0x2c:
                            fn_45fa00(
                                *(unsigned short *)(prim + 0x16),
                                *(unsigned short *)(prim + 0x0e),
                                code & 2u,
                                prim[0x0c], prim[0x0d],
                                prim[0x14], prim[0x15],
                                prim[0x1c], prim[0x1d],
                                prim[0x24], prim[0x25]);
                            break;
                        case 0x30:
                            break;
                        case 0x34:
                            fn_45fa00(
                                *(unsigned short *)(prim + 0x1a),
                                *(unsigned short *)(prim + 0x0e),
                                code & 2u,
                                prim[0x0c], prim[0x0d],
                                prim[0x18], prim[0x19],
                                prim[0x24], prim[0x25],
                                -1, -1);
                            break;
                        case 0x38:
                            break;
                        case 0x3c:
                            fn_45fa00(
                                *(unsigned short *)(prim + 0x1a),
                                *(unsigned short *)(prim + 0x0e),
                                code & 2u,
                                prim[0x0c], prim[0x0d],
                                prim[0x18], prim[0x19],
                                prim[0x24], prim[0x25],
                                prim[0x30], prim[0x31]);
                            break;
                        case 0x40:
                            break;
                        case 0x48:
                            break;
                        case 0x4c:
                            break;
                        case 0x50:
                            break;
                        case 0x58:
                            break;
                        case 0x5c:
                            break;
                        case 0x60:
                            break;
                        case 0x64:
                            fn_45fa00(
                                (unsigned int)g_004c68cc & 0xffffu,
                                *(unsigned short *)(prim + 0x0e),
                                0,
                                prim[0x0c],
                                prim[0x0d],
                                *(short *)(prim + 0x10) + prim[0x0c] - 1,
                                prim[0x0d],
                                *(short *)(prim + 0x10) + prim[0x0c] - 1,
                                *(short *)(prim + 0x12) + prim[0x0d] - 1,
                                prim[0x0c],
                                *(short *)(prim + 0x12) + prim[0x0d] - 1);
                            break;
                        case 0x68:
                            break;
                        case 0x70:
                            break;
                        case 0x74:
                            break;
                        case 0x78:
                            break;
                        case 0x7c:
                            break;
                        case 0x80:
                            *(unsigned short *)&g_004c68cc = ((DrTpage *)(prim + 0x08))->tpage;
                            g_0051057c = (*(unsigned int *)(prim + 0x08) >> 12) & 0x1e0u;
                            g_00510580 = (*(unsigned int *)(prim + 0x08) >> 8) & 0x1e0u;
                            g_004b5c80 = (*(unsigned int *)(prim + 0x08) >> 4) & 0x1e0u;
                            g_004b5c84 = *(unsigned int *)(prim + 0x08) & 0x1e0u;
                            break;
                        default:
                            fn_45b2b0(0, g_004b5ce4);
                            break;
                    }
                }
                cur = *(unsigned int *)(cur & 0xfffffffcu);
            }
        }
        g_005ea754->fn10c();
        if (g_005ea754->mode == 2) {
            fn_455030(*p, 0);
        } else {
            fn_455030(*p, 0);
        }
        g_005ea754->fn110();
    } else {
        g_00510588 = 0;
    }
    g_005d9410 = g_00546c50;
}
