/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x0041b3c0 (TU 11). Classifies ASCII char into glyph index.
 * Symbol ranges index g_004b32d2 by (ch-base). Alnum ranges (0-9,A-Z,a-z)
 * use category 0/1/2: g_004b3300[cat*2]-g_004b3300[cat*2+1]+ch. Others return 0.
 * MSVC 5.0 SP3 /nologo /Gr /O2 /c.
 */
extern unsigned short g_004b32d2[];
extern unsigned short g_004b3300[];

unsigned short __fastcall t_41b3c0(unsigned char c)
{
    unsigned char base;
    unsigned char cat;
    unsigned char ch;

    base = 0;
    ch = c;

    if (ch >= 0x20 && ch <= 0x2F) {
        base = 1;
        goto lookup;
    }
    if (ch >= 0x30 && ch <= 0x39) {
        cat = 0;
        goto alpha;
    }
    if (ch >= 0x3A && ch <= 0x40) {
        base = 0x0B;
        goto lookup;
    }
    if (ch >= 0x41 && ch <= 0x5A) {
        cat = 1;
        goto alpha;
    }
    if (ch >= 0x5B && ch <= 0x60) {
        base = 0x25;
        goto lookup;
    }
    if (ch >= 0x61 && ch <= 0x7A) {
        cat = 2;
        goto alpha;
    }
    if (ch >= 0x7B && ch <= 0x7E) {
        base = 0x3F;
        goto lookup;
    }
    return 0;

lookup:
alpha:
    if (base != 0) {
        unsigned int chi;
        unsigned int bi;
        chi = ch;
        bi = base;
        return g_004b32d2[chi - bi];
    } else {
        unsigned int idx;
        unsigned short r;
        idx = (unsigned char)cat;
        idx = idx * 4;
        r = *(unsigned short *)((char *)g_004b3300 + idx);
        r -= *(unsigned short *)((char *)g_004b3300 + idx + 2);
        r = (unsigned short)(r + c);
        return r;
    }
}
