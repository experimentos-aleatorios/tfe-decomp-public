/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00433c50..0x00433cb5 (101 B code / 112 B span, TU 16).
 * - Semantics: Scans 4 slots at self+0x150, stride 0x24. Each slot has
 *   flags at +0 and active byte at +1. mask starts at 0x100 and shifts left
 *   per slot.
 *   - flag!=0: returns first slot where active!=0 and (flags & 0x10)!=0.
 *   - flag==0: returns first slot where active==0.
 *   On match: *outMask = mask, returns slot pointer.
 *   On miss: returns 0.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen PASS (differing=0), lawcheck --strict-code CLEAN, verify --plant PLANT OK.
 */

void *__fastcall t_433c50(void *self, int flag, int *outMask)
{
    int i;
    int mask;
    unsigned char *p;

    mask = 0x100;
    if (flag != 0) {
        i = 0;
        p = (unsigned char *)self + 0x150;
        do {
            unsigned char active = p[1];
            if (active != 0) {
                if (p[0] & 0x10) {
                    goto found;
                }
            }
            i++;
            p += 0x24;
            mask <<= 1;
        } while (i < 4);
        return 0;
    } else {
        i = 0;
        p = (unsigned char *)self + 0x151;
        while (i < 4) {
            if (*p == 0) {
                goto found;
            }
            i++;
            p += 0x24;
            mask <<= 1;
        }
        return 0;
    }

found:
    *outMask = mask;
    return (unsigned char *)self + i * 0x24 + 0x150;
}
