/*
 * probes/r_405390/READABLE.c -- Clean C reconstruction of 0x00405390 (417 B code / 432 B span, TU 0)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00405390..0x00405540 (TU 0, GAME), 417 B code / 432 B span.
 * - Semantics: Polls keyboard input via fn_4582e0 into button bitmask `flags`, checks
 *   cheat-key sequences in g_004ad104[8][0x24] against g_004ad144[8] / g_004ae430, and
 *   triggers fn_405310 / fn_403a90 / fn_403b90 / fn_406450 on match.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 432/432 B exact match, 0 differing bytes, 20/20 relocs,
 *   lawcheck --strict-code CLEAN, verify.py --plant PLANT OK.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct Entry48 {
    unsigned char flag;
    unsigned char slot;
    unsigned char pad[0x46];
} Entry48;

typedef struct Slot28 {
    unsigned int f00;
    unsigned int sflags;
    unsigned int pad[5];
} Slot28;

extern Entry48 g_004ad144[8];
extern Slot28 *g_004ae430;
extern int g_004c6348;
extern short g_004ad104[8][0x24];

extern void __fastcall fn_405310(int index);
extern int __fastcall fn_4582c0(void);
extern int __fastcall fn_4582e0(int id);
extern void __fastcall fn_403a90(void);
extern void __fastcall fn_403b90(void);
extern void __fastcall fn_406450(int a);

unsigned int __fastcall t_405390(unsigned int flags, int edxMask)
{
    int result;
    int i;
    int j;

    flags = 0;

    if (fn_4582e0(0x1B)) {
        flags = 0x1000;
    }
    if (fn_4582e0(0x0D)) {
        flags |= 0x4000;
    }
    if (fn_4582e0(0x20)) {
        flags |= 0x4000;
    }
    if (fn_4582e0(0x25)) {
        flags |= 0x80;
    }
    if (fn_4582e0(0x27)) {
        flags |= 0x20;
    }
    if (fn_4582e0(0x21)) {
        flags |= 0x400;
    }
    if (fn_4582e0(0x22)) {
        flags |= 0x800;
    }
    if (fn_4582e0(0x26)) {
        flags |= 0x10;
    }
    if (fn_4582e0(0x28)) {
        flags |= 0x40;
    }

    result = fn_4582c0();
    if (result == 0) {
        return flags;
    }
    if ((result & edxMask) == result) {
        return flags;
    }

    for (i = 0; i < 8; i++) {
        Entry48 *ent = &g_004ad144[i];
        unsigned int slotIdx = ent->slot;
        Slot28 *s = &g_004ae430[slotIdx];
        if (s->sflags & 0x400) {
            unsigned char f = ent->flag;
            short sv = g_004ad104[i][(int)f];
            if (result == (int)sv || (result - 0x20) == (int)sv) {
                if (result == 0x0D) {
                    if (i == 7) {
                        for (j = 0; j < 7; j++) {
                            fn_405310(j);
                        }
                    } else {
                        fn_405310(i);
                    }
                    fn_403a90();
                    fn_403b90();
                    fn_406450(g_004c6348);
                    return flags;
                }
                ent->flag++;
            } else {
                ent->flag = 0;
            }
        }
    }

    return flags;
}
