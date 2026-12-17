/* PORT NOTES
 * r_434f00 (PC.EXE 0x00434f00..0x00435050, 324 B code / 336 B span) -- TU 18 (g18).
 * __fastcall(short *out1, short *out2) -> short.
 * Reads the active sprite table at g_00a31f90: for the current entry
 * (g_00a366b0) it loads the 7-bit slot count at +0x6f4, copies the word
 * at +0x904 to *out2 and scans the 32-byte sprite records at +0x704 for
 * a record with bit 0x2000 set.  On a hit it stores the inverted bit 14
 * of the record word to *out1, notifies fn_4409f0 and returns the low 13
 * bits.  With no active entry the screen-origin deltas are converted
 * through fn_41ae90.  Then (mode 5 only) the flags of every 0x6a sprite
 * are cleared, two globals are reset, the viewport is built through
 * fn_4412f0, the palette byte goes to *out1 and the viewport word is
 * returned.
 * Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Sprite { u8 pad[0x20]; u16 id; } Sprite;
typedef struct Obj { Sprite *spr; u8 pad4[0x28]; u8 flags2c; } Obj;
typedef struct ViewBuf { unsigned int flags; short w, h; short f8, fA; int pad; } ViewBuf;

extern int g_00a366b0;
extern int g_00a366b4;
extern u8 *g_00a31f90;
extern u16 g_00a2da54, g_00a2da5e, g_00a2da5c, g_00a2da56;
extern short g_004c6558;
extern int g_00a366c8;
extern Obj *g_00a312e4[];
extern int g_00a2da50;
extern int g_004c6410;
extern u8 g_00a3662f;

extern int __fastcall fn_41ae90(int dy, int dx);
extern void __fastcall fn_4409f0(int value);
extern int __fastcall fn_4412f0(int obj, int x, int y, ViewBuf *p);

short __fastcall t_434f00(short *out1, short *out2)
{
    int idx;
    u8 *base;
    ViewBuf result;
    int n, i;
    u16 w;

    idx = g_00a366b0;
    base = g_00a31f90;
    if (idx) {
        u16 *pw;
        idx--;
        n = base[idx + 0x6f4] & ~0x80;
        pw = (u16 *)(base + idx * 32 + 0x704);
        *out2 = *(u16 *)(base + idx * 2 + 0x904);
        for (i = 0; i < n; i++) {
            w = *pw++;
            if (w & 0x2000) {
                if (w & 0x4000)
                    *out1 = 0;
                else
                    *out1 = 1;
                fn_4409f0(g_00a366b4);
                return w & ~0xe000;
            }
        }
    } else {
        *out2 = (short)(fn_41ae90(g_00a2da56 - g_00a2da5c, g_00a2da54 - g_00a2da5e) << 4);
    }
    if (g_004c6558 == 5) {
        g_00a366c8 = 0;
        {
            int k;
            for (k = 0; k < 0x1b0; k++) {
                Obj *o = g_00a312e4[k];
                if (o && o->spr && o->spr->id == 0x6a)
                    o->flags2c &= ~4;
            }
        }
    }
    g_00a2da50 = 0;
    g_004c6410 = 0;
    fn_4412f0(0, g_00a2da56, g_00a2da54, &result);
    *out1 = g_00a3662f;
    return result.w;
}
