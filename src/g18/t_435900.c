/*
 * cand.c -- Clean C reconstruction of 0x00435900 (80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00435900..0x00435950 (80 B code / 80 B span, TU 18, GAME).
 * - Semantics: Scales a value from struct at g_004b5c58.
 *   base = (s16[+8] * s16[+0xC]) / 128 (signed, cdq/and/add/sar).
 *   If flags & 0x300000, extra scale: val = ((u16)g_00a371e0 >> 1) * base;
 *   base = val / 15 (signed magic divide).
 *   Tail-calls fn_41b960(base) (__fastcall, ecx).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Probe435900 {
    unsigned int flags;     /* +0x00 */
    unsigned char pad4[4];  /* +0x04 */
    short field_8;          /* +0x08 */
    short padA;             /* +0x0A */
    short field_C;          /* +0x0C */
} Probe435900;

extern Probe435900 *g_004b5c58;
extern int g_00a371e0;
extern void __fastcall fn_41b960(int a, int b);

void __fastcall t_435900(void)
{
    Probe435900 *p;
    int base;
    unsigned int flags;

    p = g_004b5c58;
    base = (int)p->field_8 * (int)p->field_C;
    base = base / 128;
    flags = p->flags;

    if (flags & 0x00300000) {
        int val;
        val = ((int)(unsigned short)g_00a371e0 >> 1) * base;
        base = val / 15;
    }

    fn_41b960(base, base);
}
