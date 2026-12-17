#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/*
 * PORT NOTES: PC.EXE VA 0x00448d60..0x00448fe0 (TU 24, 631 B code / 640 B span). Controller input polling & bitmask mapping.
 */
typedef struct CtrlEntry {
    unsigned short w0;
    unsigned char  b2;
    unsigned char  b3;
    unsigned char  b4;
    unsigned char  b5;
    unsigned char  pad6[0x1C];
} CtrlEntry;

typedef struct G6560Obj {
    unsigned char pad0[0x305];
    unsigned char b305;
} G6560Obj;

extern unsigned char  g_00a5c7b4;
extern unsigned char  g_004c64d1;
extern CtrlEntry      g_004c64d2[];
extern short g_004c64f4;
extern short          g_004c6514;
extern short          g_004c6518;
extern unsigned int  *g_004b5c58;
extern G6560Obj      *g_004c6560;
extern unsigned int   g_004c64a4;
extern int            g_004c64a8;
extern unsigned char  g_004b57c8;

extern void __fastcall fn_458380(void);
extern void __fastcall fn_448ce0(void);
extern void __fastcall fn_436590(void);
extern void *__fastcall fn_458470(void *p);
extern void __fastcall fn_4423d0(void *p, int arg);

unsigned int __fastcall t_448d60(int param)
{
    short bx;
    short cxv;
    unsigned int result;
    unsigned int *pb;
    unsigned char dl;
    unsigned char cl;
    int saved;
    int i;
    CtrlEntry *entry;
    unsigned char d1;

    if (g_00a5c7b4 & 4) {
        return 0;
    }

    fn_458380();
    fn_448ce0();

    bx = g_004c6514;
    cxv = g_004c6518;

    if (bx != 0 && cxv != 1) {
        d1 = g_004c64d1;
        pb = g_004b5c58;
        if ((d1 & 0xF0) == 0x40) {
            result = (~g_004c64d2[cxv].w0) & 0xFFFFu;
        } else {
            result = (~g_004c64d2[cxv].w0) & 0xFFFFu;
            entry = &g_004c64d2[cxv];
            if ((pb[0] & 0x40000u) == 0 && (pb[0] & 0x10u) == 0) {
                G6560Obj *obj = g_004c6560;
                dl = entry->b4;
                result &= 0xFFFFFF0Fu;
                if (dl <= 0x40u) {
                    cl = obj->b305;
                    result |= 0x80u;
                    if (cl == 1) result |= 0x10u;
                    if (cl == 4) result |= 0x40u;
                    if (cl == 5) result |= 0x2010u;
                    if (cl == 8) result |= 0x2040u;
                }
                if (dl >= 0xC0u) {
                    cl = obj->b305;
                    result |= 0x20u;
                    if (cl == 1) result |= 0x10u;
                    if (cl == 4) result |= 0x40u;
                    if (cl == 5) result |= 0x2010u;
                    if (cl == 8) result |= 0x2040u;
                }
                if ((result & 0x50u) == 0) {
                    cl = entry->b5;
                    if (cl < 0x5Cu) {
                        if (cl > 4u) result |= 0x2010u;
                    }
                    if (cl <= 4u) result |= 0x10u;
                    if (cl > 0xA4u) {
                        if (cl < 0xF8u) result |= 0x2040u;
                    }
                    if (cl >= 0xF8u) result |= 0x40u;
                }
                cl = entry->b2;
                if (cl < 8u) {
                    if ((result & 0x300u) == 0) result |= 0x101u;
                }
                if (cl > 0xF8u) {
                    if ((result & 0x300u) == 0) result |= 0x201u;
                }
                cl = entry->b3;
                if (cl < 8u) {
                    if ((result & 0xC00u) == 0) result |= 0x401u;
                }
                if (cl > 0xF8u) {
                    if ((result & 0xC00u) == 0) result |= 0x801u;
                }
                {
                    unsigned short w0v = entry->w0;
                    if ((w0v & 2) == 0) result = 0x300u;
                    if ((w0v & 4) == 0) result |= 0x200u;
                }
            }
        }

        if (bx & 2) {
            result |= (~(g_004c64f4 & 0xffff)) * 0x10000;
        }

        if ((pb[0] & 0x42010u) != 0)
            return result;
        if (g_004c64a4 & result) {
            saved = result;
            result = result & ~g_004c64a4;
            g_004c64a4 &= saved;
        } else {
            g_004c64a4 = 0;
        }
        return result;
    }

    if (param != 0) {
        unsigned int *p = g_004b5c58;
        unsigned int f = *p;
        if ((f & 8u) == 0 && (f & 0x10342610u) == 0) {
            i = 5;
            do {
                fn_458470(0);
                fn_448ce0();
                i--;
            } while (i != 0);
            bx = g_004c6514;
            cxv = g_004c6518;
        }
    }

    if (bx == 0 || cxv == 1) {
        if (param != 0) {
            unsigned int *p = g_004b5c58;
            unsigned int f = *p;
            if ((f & 0x10342610u) == 0 && (f & 8u) == 0) {
                fn_436590();
                *g_004b5c58 |= 0x10000000u;
                g_004c64a8 = 10;
                fn_4423d0(&g_004b57c8, 0x10);
            }
        }
    }

    return 0;
}
