/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0041ba80..0x0041bb94 (TU 11, GAME).
 * - Scans 3 intervals b->lo[i]..b->hi[i], testing current/end/bound values against them.
 * - Sets p->flags248 bit 0x10 and calls fn_40ec70(p,0) when interval active.
 * - Returns bitmask (bits 0,1,2,4).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct P1_41ba80 {
    char _pad[0x248];
    unsigned int flags248;
} P1_41ba80;

typedef struct P2_41ba80 {
    unsigned int field0;
    int lo[3];
    int hi[3];
} P2_41ba80;

void __fastcall fn_40ec70(P1_41ba80 *p, int a);

int __fastcall t_41ba80(P1_41ba80 *p, P2_41ba80 *b, int width, int bound,
                        int cur, int unused, int end, int chkA, int chkB)
{
    int i;
    int result;
    int lo;
    int hi;
    int diff;

    result = 0;
    for (i = 0; i < 3; i++) {
        lo = b->lo[i];
        if (chkB < lo || (p->flags248 & 0x10) != 0) {
            if (chkA >= lo) {
                if (i < 2) {
                    if (lo == b->hi[i + 1])
                        continue;
                }
                p->flags248 |= 0x10;
                fn_40ec70(p, 0);
            }
        }

        hi = b->hi[i];
        if (cur > hi) {
            if (bound < hi) {
                result |= 2;
            }
            continue;
        }

        diff = hi - lo;
        if (cur >= hi) {
            if (bound < hi)
                result |= 2;
            if (cur == hi)
                result |= 4;
            continue;
        }

        if (cur >= lo) {
            if (diff > width) {
                result |= 1;
                return result;
            }
            result |= 4;
            continue;
        }

        if (end >= lo) {
            if (end > hi) {
                if (i == 0) {
                    int d;
                    d = lo - cur;
                    if (d <= width) {
                        if (b->field0 & 0x200)
                            return result | 1;
                    }
                }
                if (diff > width)
                    return result | 1;
                if (lo - cur > width)
                    return result | 1;
            } else {
                return result | 1;
            }
        }
    }

    return result;
}
