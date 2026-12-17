#include <stdio.h>
/*
 * probes/r_410b30/cand.c -- Clean C reconstruction of 0x00410b30
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00410b30 (227 B code / 240 B span), TU 0, GAME.
 * - Semantics: Scans a 32-entry global table; for entries matching this->field_2BC
 *   and passing a query callback with flag 0x1000 set, clamps this->field_2B6 down
 *   to the queried value if within 48 units. Then clears several state fields and
 *   conditionally clears field_2A8; sets field_2CE to 0x400 and clears bit 0x2000
 *   in field_248.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct ScanEntry {
    unsigned short id;          /* +0x00 */
    short          flags;       /* +0x02 */
    unsigned char  pad04[0x78]; /* +0x04..+0x7B */
} ScanEntry; /* sizeof == 0x7C */

typedef struct ScanResult {
    unsigned int   flags;       /* +0x00 */
    unsigned char  pad04[0x06]; /* +0x04..+0x09 */
    short          value;       /* +0x0A */
    unsigned char  pad0C[0x04]; /* +0x0C..+0x0F */
} ScanResult; /* sizeof == 0x10 */

typedef struct This410B30 {
    unsigned char  pad000[0x248];
    unsigned int   field_248; /* +0x248 */
    unsigned char  pad24C[0x54];
    short          field_2A0; /* +0x2A0 */
    short          field_2A2; /* +0x2A2 */
    short          field_2A4; /* +0x2A4 */
    short          field_2A6; /* +0x2A6 */
    short          field_2A8; /* +0x2A8 */
    short          field_2AA; /* +0x2AA */
    short          field_2AC; /* +0x2AC */
    unsigned char  pad2AE[0x08];
    short          field_2B6; /* +0x2B6 */
    unsigned char  pad2B8[0x04];
    unsigned short field_2BC; /* +0x2BC */
    unsigned char  pad2BE[0x10];
    short          field_2CE; /* +0x2CE */
    unsigned char  pad2D0[0x0A];
    short          field_2DA; /* +0x2DA */
    unsigned char  pad2DC[0x10];
    unsigned char  field_2EC; /* +0x2EC */
    unsigned char  pad2ED[0x04];
    unsigned char  field_2F1; /* +0x2F1 */
} This410B30;

extern ScanEntry g_00a2fc54[];
extern void __fastcall fn_43b0f0(unsigned short id, ScanResult *out);

void __fastcall t_410b30(This410B30 *self)
{
    unsigned char ec;
    ec = self->field_2EC;
    if (ec == 0) {
        ScanEntry *e;
        int i;
        e = g_00a2fc54;
        i = 32;
        do {
            e->flags &= ~0x1000;
            if (e->id != 0 && e->id == self->field_2BC) {
                ScanResult res;
                fn_43b0f0(e->id, &res);
                if (res.flags & 0x1000) {
                    if (self->field_2B6 > res.value && self->field_2B6 - res.value < 0x30) {
                        self->field_2B6 = res.value;
                    }
                }
            }
            e++;
            i--;
        } while (i != 0);
    }

    {
        unsigned char cl;
        short zero;
        cl = self->field_2EC;
        zero = 0;
        self->field_2AC = zero;
        self->field_2AA = zero;
        self->field_2A6 = zero;
        self->field_2A4 = zero;
        self->field_2A2 = zero;
        self->field_2A0 = zero;
        self->field_2DA = zero;
        if (cl == 0) {
            if (self->field_2F1 == 0) {
                self->field_2A8 = zero;
            }
        }
    }

    self->field_2CE = 0x400;
    self->field_248 &= 0xFFFFDFFF;
}
