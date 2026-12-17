/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00444a50..0x00444d40 (738 B code / 752 B span), TU 24.
 * - Calling convention: __fastcall(ShapeGroup *p, short dx, short delta, short dy), ret 0x8.
 * - Walks a variable-length shape record stream: each record begins with an
 *   (x, y) pair followed by 4-bit sub-record flags in p->sub_flags; bits 1/2/4
 *   select optional sub-records dispatched to fn_444a10, bit 8 advances past
 *   the variable tail. Every iteration shifts sub_flags right by 4.
 * - Finally shifts auxiliary coordinate blocks in p->aux selected by header
 *   flags 0x4000 / 0x2000 / 0x1000.
 * - The 3 standard C89 `do { ... } while (0);` sub-record offset barriers
 *   preserve MSVC 5.0 C2 basic-block splitting across the `+ 6` step (preventing
 *   Pass-25 live-range merge with `dy` in `edi`, matching the macro expansion
 *   style used in src/g25/t_44e310.c).
 */

typedef struct ShapeRec {
    short pad0;  /* 0x00 */
    short a;     /* 0x02 */
    short b;     /* 0x04 */
    short c;     /* 0x06 */
    short pad8;  /* 0x08 */
    short count; /* 0x0A */
} ShapeRec;

typedef struct ShapeGroup {
    int flags;              /* 0x00 */
    int mode;               /* 0x04 */
    int pad08[4];           /* 0x08..0x17 */
    unsigned int sub_flags; /* 0x18 */
    short *records;         /* 0x1C */
    short *aux;             /* 0x20 */
} ShapeGroup;

void __fastcall fn_444a10(ShapeRec *p, short dx, short delta, short dy);

int __fastcall t_444a50(ShapeGroup *p, short dx, short delta, short dy)
{
    short bx;
    unsigned int slot14;
    int slot18;
    ShapeGroup *saved_p;
    int mode;
    short *esi;
    int flags;
    int edi_off;
    int ebp_off;
    int has_bit2;
    int eax_off;
    int t;
    int cval;
    int edxv;
    int eax2;
    int t2;
    int c2;
    int d2;
    int adv;
    int adv2;
    short *q;
    short *r;
    int cnt;

    bx = dx;
    saved_p = p;

    if ((p->flags >> 8) & 0x03) {
        return 0;
    }

    mode = p->mode & 0x0F;
    if (mode == 0) {
        goto tail_flags;
    }

    esi = p->records;
    slot14 = p->sub_flags;
    esi[0] += bx;
    esi[1] += dy;
    esi += 2;

    if (mode <= 0) {
        goto tail_flags;
    }
    slot18 = mode;
    while (slot18 != 0) {
        esi[0] += bx;
        esi[1] += dy;
        flags = slot14;

        if ((flags & 7) == 0) {
            if (flags & 8) {
                adv = esi[5];
                esi = esi + adv + 5;
            } else {
                esi += 5;
            }
        } else {
            edi_off = 6;

            if (flags & 1) {
                t = esi[11];
                eax_off = t * 2 + 12;
                t = esi[eax_off];
                edxv = t + eax_off;
                eax_off = edxv + t * 2;
                cval = esi[eax_off + 1];
                eax_off += cval;
                cval = esi[eax_off + 2];
                if (cval != 0) {
                    if (cval & 0xFF)
                        eax_off += 3 * (cval & 0xFF) + 2;
                    if (cval & 0xFF00)
                        eax_off += 3 * (cval >> 8) + 2;
                }
                cval = esi[eax_off + 3];
                if (cval != 0) {
                    edxv = cval & 0xFF;
                    if (edxv != 0) {
                        eax_off = eax_off + edxv * 4 + 1;
                    }
                    if (cval & 0xFF00) {
                        cval >>= 8;
                        eax_off = eax_off + cval * 4 + 1;
                    }
                }
                cval = esi[eax_off + 4];
                edxv = cval;
                edxv <<= 3;
                edxv -= cval;
                eax_off += edxv;
                cval = esi[eax_off + 5];
                do { edi_off = eax_off + cval * 6; } while (0);
                edi_off += 6;
            }

            has_bit2 = flags & 2;
            ebp_off = edi_off;

            if (has_bit2 != 0) {
                do { eax2 = edi_off + esi[edi_off + 5] * 2; } while (0);
                eax2 += 6;
                t2 = esi[eax2];
                d2 = t2 + eax2;
                eax2 = d2 + t2 * 2;
                c2 = esi[eax2 + 1];
                eax2 += c2;
                c2 = esi[eax2 + 2];
                if (c2 != 0) {
                    if (c2 & 0xFF)
                        eax2 += 3 * (c2 & 0xFF) + 2;
                    if (c2 & 0xFF00)
                        eax2 += 3 * (c2 >> 8) + 2;
                }
                c2 = esi[eax2 + 3];
                if (c2 != 0) {
                    d2 = c2 & 0xFF;
                    if (d2 != 0) {
                        eax2 = eax2 + d2 * 4 + 1;
                    }
                    if (c2 & 0xFF00) {
                        c2 >>= 8;
                        eax2 = eax2 + c2 * 4 + 1;
                    }
                }
                c2 = esi[eax2 + 4];
                d2 = c2;
                d2 <<= 3;
                d2 -= c2;
                eax2 += d2;
                c2 = esi[eax2 + 5];
                do { ebp_off = eax2 + c2 * 6; } while (0);
                ebp_off += 6;
            }

            if (flags & 1) {
                fn_444a10((ShapeRec *)(esi + 6), bx, delta, dy);
            }
            if (has_bit2 != 0) {
                fn_444a10((ShapeRec *)(esi + edi_off), bx, delta, dy);
            }
            if (flags & 4) {
                fn_444a10((ShapeRec *)(esi + ebp_off), bx, delta, dy);
            }

            adv2 = esi[5];
            esi = esi + adv2 + 5;
        }

        slot14 >>= 4;
        slot18--;
    }

tail_flags:
    p = saved_p;

    if (p->flags & 0x4000) {
        q = p->aux;
        q[2] += delta;
        q += 3;
        cnt = (unsigned short)q[0];
        q += 1;
        if (cnt > 0) {
            do {
                q[0] += bx;
                q[1] += dy;
                q += 2;
                cnt--;
            } while (cnt != 0);
        }
    }

    if (p->flags & 0x2000) {
        q = p->aux;
        r = &q[(unsigned short)q[0]];
        r[0] += delta;
        q = r;
        q++;
        cnt = (unsigned short)q[0];
        q++;
        if (cnt > 0) {
            do {
                q[0] += bx;
                q[1] += dy;
                q += 2;
                cnt--;
            } while (cnt != 0);
        }
    }

    if (p->flags & 0x1000) {
        q = p->aux;
        r = &q[(unsigned short)q[1]];
        r[0] += delta;
        q = r;
        cnt = (unsigned short)q[1];
        q += 1;
        if (cnt != 0) {
            q += 1;
        }
        if (cnt > 0) {
            do {
                q[0] += bx;
                q[1] += dy;
                q += 2;
                cnt--;
            } while (cnt != 0);
        }
        return (int)q;
    }

    return p->flags;
}
