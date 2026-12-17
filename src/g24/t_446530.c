#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
/* PORT NOTES:
 * Target: PC.EXE VA 0x00446530 (564 B code / 576 B span, TU 24).
 * Pure C reconstruction; MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */
typedef struct SVector { short vx, vy, vz, pad; } SVector;
typedef struct InputRec { unsigned char count; unsigned char pad[0x13]; unsigned char *data; } InputRec;
typedef struct VertEntry { int pos; short w; short pad; } VertEntry;
typedef struct OutRec {
    int field_00;
    union { int value; struct { unsigned char b0, b1, b2, flags; } bytes; } field_04;
    int field_08;
    union { int value; struct { unsigned short lo, tex; } words; } field_0c;
    int field_10;
    union { int value; struct { unsigned short lo, flags; } words; } field_14;
    int field_18;
    short field_1c;
    short pad1e;
} OutRec;
extern SVector g_546b96[4];
extern int g_546bbc;
extern OutRec *g_00a2d7d0;
extern int g_00a2d7e0;
extern int g_00a2da50;
extern unsigned short g_00a31f94[][8];
extern void __fastcall fn_45f2c0(void);
extern int __fastcall fn_459ee0(void);
extern void __fastcall fn_454d20(int *arg, OutRec *out);

void __fastcall t_446530(InputRec *rec, VertEntry *verts, int *arg38, int *arg3c, unsigned char flags, int shift)
{
    int outCount;
    unsigned char flagByte;
    unsigned int flagWord;
    unsigned char *data;
    OutRec *out;
    int loopCount;
    unsigned char *p;
    int idx0;
    int idx1;
    int idx2;
    int pos0;
    int pos1;
    int pos2;
    int v;
    int lodIdx;

    outCount = g_00a2d7e0;
    data = rec->data;
    out = g_00a2d7d0;
    flagByte = 0;
    flagWord = 0;
    if (flags & 2) { flagByte = 2; flagWord = 0x40; }
    if (flags & 1) { flagByte = 2; flagWord = 0x20; }
    {
        int c = (unsigned char)rec->count;
        if (c <= 0) goto done;
        p = data + 0x11;
        loopCount = c;
    }
    do {
        idx0 = (unsigned char)p[-1];
        idx1 = (unsigned char)p[0];
        idx2 = (unsigned char)p[1];
        pos2 = verts[idx2].pos;
        pos1 = verts[idx1].pos;
        pos0 = verts[idx0].pos;
        g_546b96[0].vx = (short)pos0;
        g_546b96[0].vy = ((short *)&pos0)[1];
        g_546b96[1].vx = (short)pos1;
        g_546b96[1].vy = ((short *)&pos1)[1];
        g_546b96[2].vx = (short)pos2;
        g_546b96[2].vy = ((short *)&pos2)[1];
        fn_45f2c0();
        v = (int)verts[idx0].w + (int)verts[idx1].w + (int)verts[idx2].w * 2;
        v >>= shift;
        if (v < 0) v = 0;
        if (v > 0x7ff) v = 0x7ff;
        if (g_546bbc > 0) {
            out->field_08 = verts[idx0].pos;
            out->field_10 = verts[idx1].pos;
            out->field_18 = verts[idx2].pos;
            out->field_0c.value = *(int *)(p - 13);
            out->field_14.value = *(int *)(p - 9);
            out->field_1c = *(short *)(p - 5);
            out->field_14.words.flags |= (unsigned short)flagWord;
            if (fn_459ee0()) {
                lodIdx = 0;
                out->field_0c.words.tex = g_00a31f94[*(unsigned short *)(p - 3)][0];
            } else if (g_00a2da50) {
                lodIdx = v - 0x17d;
                if (lodIdx > 0) {
                    if (lodIdx > 0x1c0) lodIdx = 7;
                    else lodIdx >>= 6;
                    out->field_0c.words.tex = g_00a31f94[*(unsigned short *)(p - 3)][lodIdx];
                } else {
                    lodIdx = 0;
                    out->field_0c.words.tex = g_00a31f94[*(unsigned short *)(p - 3)][0];
                }
            } else {
                lodIdx = 0;
                out->field_0c.words.tex = g_00a31f94[*(unsigned short *)(p - 3)][0];
            }
            if (((unsigned char)(flagByte | p[-14])) & 2) {
                if (v > 0x17d)
                    out->field_04.value = arg3c[lodIdx];
                else
                    out->field_04.value = arg3c[0];
            } else {
                out->field_04.value = arg3c[0];
            }
            out->field_04.bytes.flags = (unsigned char)(flagByte | p[-14]);
            fn_454d20(arg38 + v, out);
            out++;
            outCount++;
        }
        p += 0x14;
        loopCount--;
    } while (loopCount != 0);
done:
    g_00a2d7d0 = out;
    g_00a2d7e0 = outCount;
}
