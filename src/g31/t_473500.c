/* PORT NOTES:
 * __fastcall(ecx=a, edx=b, stack=c) -> unsigned char.
 * Frame is 0x110: four 4-byte slots at +0x10..+0x1f plus buf[256] at +0x20.
 * Walks three 64-entry segment tables and decrements a 256-entry counter
 * array initialized to 3, expanding the a/b/c coordinates outward.
 */
#pragma intrinsic(memset)
#include <string.h>

extern int g_007a0c1c[64];
extern int g_007a0d1c[64];
extern int g_007a0e1c[64];
extern unsigned char g_007a0f1c[256];
extern unsigned char g_007a101c[256];
extern unsigned char g_007a111c[256];

unsigned char __fastcall t_473500(int a, int b, int c)
{
    unsigned char buf[256];
    short aLo, bLo, cLo;
    short aHi, bHi, cHi;
    unsigned char hi;
    unsigned val;
    int i, lo, n;

    if (a > 0x3f) return 0;
    if (a < 0) return 0;
    if (b < 0) return 0;
    if (b > 0x3f) return 0;
    if (c < 0) return 0;
    if (c > 0x3f) return 0;

    aLo = aHi = (unsigned char)a;
    bLo = bHi = (unsigned char)b;
    cLo = cHi = (unsigned char)c;
    memset(buf, 3, sizeof(buf));

    val = g_007a0c1c[aHi];
    if (val != -1) {
        lo = val & 0xff;
        hi = (val >> 8) & 0xff;
        for (i = lo; i <= hi; i++)
            buf[g_007a0f1c[i]]--;
    }
    val = g_007a0d1c[bHi];
    if (val != -1) {
        lo = val & 0xff;
        hi = (val >> 8) & 0xff;
        for (i = lo; i <= hi; i++)
            buf[g_007a101c[i]]--;
    }
    val = g_007a0e1c[cHi];
    if (val != -1) {
        lo = val & 0xff;
        hi = (val >> 8) & 0xff;
        for (i = lo; i <= hi; i++)
            if (--buf[g_007a111c[i]] == 0)
                return g_007a111c[i];
    }

    for (n = 0x3f; n >= 0; n--) {
        if (aLo > 0) {
            aLo--;
            val = g_007a0c1c[aLo];
            if (val != -1) {
                lo = val & 0xff;
                hi = (val >> 8) & 0xff;
                for (i = lo; i <= hi; i++)
                    if (--buf[g_007a0f1c[i]] == 0)
                        return g_007a0f1c[i];
            }
        }
        if (aHi < 0x3f) {
            aHi++;
            val = g_007a0c1c[aHi];
            if (val != -1) {
                lo = val & 0xff;
                hi = (val >> 8) & 0xff;
                for (i = lo; i <= hi; i++)
                    if (--buf[g_007a0f1c[i]] == 0)
                        return g_007a0f1c[i];
            }
        }
        if (bLo > 0) {
            bLo--;
            val = g_007a0d1c[bLo];
            if (val != -1) {
                lo = val & 0xff;
                hi = (val >> 8) & 0xff;
                for (i = lo; i <= hi; i++)
                    if (--buf[g_007a101c[i]] == 0)
                        return g_007a101c[i];
            }
        }
        if (bHi < 0x3f) {
            bHi++;
            val = g_007a0d1c[bHi];
            if (val != -1) {
                lo = val & 0xff;
                hi = (val >> 8) & 0xff;
                for (i = lo; i <= hi; i++)
                    if (--buf[g_007a101c[i]] == 0)
                        return g_007a101c[i];
            }
        }
        if (cLo > 0) {
            cLo--;
            val = g_007a0e1c[cLo];
            if (val != -1) {
                lo = val & 0xff;
                hi = (val >> 8) & 0xff;
                for (i = lo; i <= hi; i++)
                    if (--buf[g_007a111c[i]] == 0)
                        return g_007a111c[i];
            }
        }
        if (cHi < 0x3f) {
            cHi++;
            val = g_007a0e1c[cHi];
            if (val != -1) {
                lo = val & 0xff;
                hi = (val >> 8) & 0xff;
                for (i = lo; i <= hi; i++)
                    if (--buf[g_007a111c[i]] == 0)
                        return g_007a111c[i];
            }
        }
    }
    return 0;
}
