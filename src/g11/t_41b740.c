#include <stddef.h>
/*
 * src/g11/t_41b740.c -- reconstruction of 0x0041b740
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041b740 (TU 11, GAME), MSVC 5.0 SP3 /Gr /O2 /c.
 * - The active mask and the five 0x80-byte slots are one array of Slot80:
 *   element 0 is the mask at 0xa5c340 and elements 1..5 are the slots at
 *   0xa5c3c0..0xa5c63f.  A byte store to a slot therefore forces the mask
 *   to be reloaded, exactly as in the target disassembly.
 * - Draw header packs the match count and low index into one byte, then the
 *   0x6c-byte sprite header is copied into the 0x400-byte draw buffer.
 */
#pragma intrinsic(memcpy)

typedef struct Slot80 {
    unsigned char val;
    unsigned char pad[0x7f];
} Slot80;

typedef struct Sprite {
    unsigned char pad[0x46];
    unsigned short x;
    unsigned short y;
    unsigned char rest[0x100];
} Sprite;

extern Slot80 g_00a5c340[6];
extern unsigned char g_00a5c240[];
extern unsigned char g_00a6900a;
extern unsigned char g_00a6900b;
extern int g_00a5c63c;
extern const char g_004ad0e8[];
extern Sprite *g_004b5c58;

extern unsigned char __fastcall fn_41b250(int a, const char *s);
extern void __fastcall fn_41b270(int a, const char *s);
extern unsigned char __fastcall fn_41b2b0(int a, const char *s, int n);
extern unsigned char __fastcall fn_41b2a0(int a, const char *s, void *buf, int n);
extern unsigned int __fastcall fn_436820(void);
extern void __fastcall fn_45a020(void *dst, int n);

unsigned char __fastcall t_41b740(unsigned char id)
{
    unsigned char ch;
    int mask;
    int i;
    int n;
    int off;

    if ((1 << id) & g_00a5c340[0].val) {
        g_00a5c340[0].val &= ~(unsigned char)(1 << id);
        for (i = 0; i < 5; i++) {
            if ((g_00a5c340[0].val & (1 << i)) != 0) {
                unsigned char a = g_00a5c340[id + 1].val;
                if (((a ^ g_00a5c340[i + 1].val) & 0x1f) == 0 && (a & 0xe0) < (g_00a5c340[i + 1].val & 0xe0))
                    { int hi = g_00a5c340[i + 1].val; hi >>= 5; hi--; g_00a5c340[i + 1].val = (unsigned char)((hi << 5) | (g_00a5c340[i + 1].val & 0x1f)); }
            }
        }
    }

    g_00a5c340[0].val |= (unsigned char)(1 << id);
    off = (id + 3) * 0x80;
    ch = (unsigned char)fn_436820();
    g_00a5c240[off] = ch;
    mask = *(int *)&g_00a5c240[0x100];
    n = 0;
    i = n;
    mask &= 0xff;
    for (; i < 5; i++) {
        if ((mask & (1u << i)) != 0 &&
            (g_00a5c340[i + 1].val & 0x1f) == ch)
            n++;
    }

    g_00a5c240[off] = (unsigned char)((n << 5) | (ch & 0x1f));

    g_004b5c58->x += g_00a6900a;
    g_004b5c58->y += g_00a6900b;
    memcpy(&g_00a5c240[off + 4], g_004b5c58, 108);
    g_004b5c58->x -= g_00a6900a;
    g_004b5c58->y -= g_00a6900b;

    n = 0;
    for (i = 0; i < 0x3fc; i++)
        n += g_00a5c240[i];
    g_00a5c63c = n;

    if (fn_41b250(0, g_004ad0e8))
        fn_41b270(0, g_004ad0e8);

    n = fn_41b2b0(0, g_004ad0e8, 0x400);
    if (n != 0)
        n = fn_41b2a0(0, g_004ad0e8, g_00a5c240, 0x400);

    fn_45a020(g_00a5c240, 0x400);
    if (n)
        return 1;
    return 0;
}
