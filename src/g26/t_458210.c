/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00458210..0x00458275 (102 bytes). __fastcall, arg in ECX (p).
 * - If p == NULL: return. Reads flags at p+0x00.
 *   - if (flags & 0x0200): g_004b5dac = (p->p18 != NULL) ? 1 : 0.
 *   - if (flags & 0x0040): g_004b5db0 = (int)(short)p->s10 << 2.
 *   - if (flags & 0x0080): g_004b5db4 = (int)(short)p->s12 << 2.
 *   - if (g_004b5dac != 0) fn_457a60(g_004b5db0, g_004b5db4); else fn_457a60(0, 0).
 * - Globals: g_004b5dac (0x004b5dac), g_004b5db0 (0x004b5db0), g_004b5db4 (0x004b5db4).
 * - Callee: fn_457a60 (0x00457a60), __fastcall (ecx, edx).
 */

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    unsigned int flags;      /* +0x00 */
    char pad04[12];          /* +0x04..+0x0F */
    short s10;               /* +0x10 */
    short s12;               /* +0x12 */
    char pad14[4];           /* +0x14..+0x17 */
    void *p18;               /* +0x18 */
} S458210;

extern int g_004b5dac;
extern int g_004b5db0;
extern int g_004b5db4;

extern void __fastcall fn_457a60(int a, int b);

void __fastcall t_458210(S458210 *p)
{
    if (p == NULL) {
        return;
    }

    {
        unsigned int f = p->flags;

        if (f & 0x00000200u) {
            g_004b5dac = (p->p18 != NULL) ? 1 : 0;
        }

        if (f & 0x00000040u) {
            g_004b5db0 = ((int)p->s10) << 2;
        }

        if (f & 0x00000080u) {
            g_004b5db4 = ((int)p->s12) << 2;
        }

        if (g_004b5dac != 0) {
            fn_457a60(g_004b5db0, g_004b5db4);
        } else {
            fn_457a60(0, 0);
        }
    }
}
