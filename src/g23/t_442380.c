/*
 * probes/r_442380/READABLE.c -- Clean C reconstruction of 0x00442380
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00442380..0x004423c4 (68 B code / 80 B span, TU 23).
 * - Semantics: Initializes 320 entries (stride 0x28) at self+0xed44 with
 *   bytes {r0=0x80, g0=0x80, b0=0x80, code=0x2c}, then calls
 *   fn_4425d0(self, &g_004b5728[i], 1) for 58 entries in a 16-byte table
 *   at 0x004b5728..0x004b5ac8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 80/80 B, 0 differing bytes, lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct PolyEntry {
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char code;
    unsigned char pad4[36];
} PolyEntry; /* sizeof == 0x28 */

typedef struct TblEntry {
    unsigned char data[16];
} TblEntry; /* sizeof == 0x10 */

extern TblEntry g_004b5728[58];
extern void __fastcall fn_4425d0(void *self, TblEntry *entry, int arg);

void __fastcall t_442380(void *self)
{
    unsigned char *p;
    int i;

    p = (unsigned char *)self + 0xed44;
    for (i = 0; i < 0x140; i++) {
        p[3] = 0x2c;
        p[0] = 0x80;
        p[1] = 0x80;
        p[2] = 0x80;
        p += 0x28;
    }

    {
        TblEntry *e;
        for (e = g_004b5728; (int)e < (int)(g_004b5728 + 58); e++) {
            fn_4425d0(self, e, 1);
        }
    }
}
