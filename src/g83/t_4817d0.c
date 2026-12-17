/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004817d0..0x004818a4 (GAME, TU83), 211 bytes code.
 * - t_4817d0: buf = malloc(0x40000); p = buf; reads g_00a86160->mode (+0x2C).
 *   mode==0x10: r<0x20,g<0x40,b<0x20, clamps r<=0xF,g<=0x1F,b<=0xF,
 *     v = (cr<<12)|(cg<<6)|(cb*2), *p++ = v|(v<<16).
 *   else:       r<0x20,g<0x20,b<0x20, clamps r<=0xF,g<=0xF,b<=0xF,
 *     v = (cr<<11)|(cg<<6)|(cb*2), *p++ = v|(v<<16).
 *   Returns the allocated buffer.
 */

typedef struct SomeObj {
    unsigned char pad_00[0x2C];
    int mode;
} SomeObj;

extern SomeObj *g_00a86160;
extern void * __cdecl fn_49d140(unsigned int size);

unsigned int * __fastcall t_4817d0(void)
{
    unsigned int *buf;
    unsigned int *p;
    unsigned int r, g, b;
    unsigned int v;

    buf = (unsigned int *)fn_49d140(0x40000u);
    p = buf;
    if (g_00a86160->mode == 0x10) {
        for (r = 0; r < 0x20; r++) {
            for (g = 0; g < 0x40; g++) {
                for (b = 0; b < 0x20; b++) {
                    v = (r > 0x0F ? 0x0F : r) << 12;
                    v |= (g > 0x1F ? 0x1F : g) << 6;
                    v |= (b > 0x0F ? 0x0F : b) * 2;
                    *p++ = v | (v << 16);
                }
            }
        }
    } else {
        for (r = 0; r < 0x20; r++) {
            for (g = 0; g < 0x20; g++) {
                for (b = 0; b < 0x20; b++) {
                    v = (r > 0x0F ? 0x0F : r) << 11;
                    v |= (g > 0x0F ? 0x0F : g) << 6;
                    v |= (b > 0x0F ? 0x0F : b) * 2;
                    *p++ = v | (v << 16);
                }
            }
        }
    }
    return buf;
}
