/* PORT NOTES:
 * Target: PC.EXE VA 0x00453ce0 (TU 26, GAME) -- arc clipping / merge pass.
 * __fastcall(ecx = angle).  Records are 10-byte rows: v0/v1 are the angular
 * endpoints, a flag byte at +8 and a kind byte at +9.  Rows of queue1 are
 * folded into the queue2 arc list; overlapping arcs merge, marked arcs drop.
 * The state block layout mirrors verified src/g00/t_408140.c.
 */
typedef struct Rec {
    short v0;
    short v1;
    short v2;
    short v3;
    unsigned char flag;
    unsigned char kind;
} Rec;

typedef struct State {
    int queue2Count;
    int queue1Count;
    Rec queue2[200];
    Rec queue1[1000];
} State;

typedef struct Entry {
    int a;
    int b;
    unsigned char pad[0x48];
    int buf0;
    int buf1;
    short s58;
    short s5a;
    short s5c;
    short s5e;
    short s60;
    short s62;
} Entry;

extern State g_00a69368;
extern int __fastcall fn_453560(Entry *base, int count);

#define IN_RANGE(v, a, b, r)                                    \
    do {                                                        \
        (r) = ((v) >= (a) && (v) <= (b)) ||                      \
              ((v) + 0x10000 >= (a) && (v) + 0x10000 <= (b));    \
    } while (0)

int __fastcall t_453ce0(int angle)
{
    int i;
    int j;
    int lo;
    int hi;
    int olo;
    int ohi;
    int off;
    int r;
    short keep;
    short li;
    short hif;
    Rec *p;
    Rec *q;

    g_00a69368.queue2Count = 0;
    for (i = 0; i < g_00a69368.queue1Count; i++) {
        p = &g_00a69368.queue1[i];
        lo = p->v0;
        hi = p->v1;
        if (lo > hi)
            hi += 0x10000;
        if (p->kind != 0) {
            if (p->kind == 1) {
                lo -= angle;
                hi += angle;
            } else {
                off = (p->kind << 16) / 360;
                lo -= off;
                hi += off;
            }
        }
        keep = 1;
        for (j = 0; j < g_00a69368.queue2Count; j++) {
            q = &g_00a69368.queue2[j];
            olo = q->v0;
            ohi = q->v1;
            if (olo > ohi)
                ohi += 0x10000;
            IN_RANGE(lo, olo, ohi, li);
            IN_RANGE(hi, olo, ohi, hif);
            if (li && hif) {
                if (lo > hi)
                    hi += 0x10000;
                if ((lo >= olo && hi <= ohi) ||
                    (lo + 0x10000 >= olo && hi + 0x10000 <= ohi)) {
                    keep = 0;
                } else {
                    g_00a69368.queue2[0].v1 = 0;
                    g_00a69368.queue2[0].v0 = 0;
                    g_00a69368.queue2[0].flag = 0;
                    g_00a69368.queue2Count = 1;
                    return 1;
                }
                break;
            }
            else if (li || hif) {
                if (li)
                    lo = olo;
                if (hif)
                    hi = ohi;
            }
        }
        if (keep != 0 && hi != lo) {
            if (hi - lo >= 0x10000) {
                g_00a69368.queue2[0].v1 = 0;
                g_00a69368.queue2[0].v0 = 0;
                g_00a69368.queue2[0].flag = 0;
                g_00a69368.queue2Count = 1;
                return 1;
            }
            g_00a69368.queue2[g_00a69368.queue2Count].flag = 0;
            g_00a69368.queue2[g_00a69368.queue2Count].v0 = lo;
            g_00a69368.queue2[g_00a69368.queue2Count].v1 = hi;
            g_00a69368.queue2Count++;
        }
    }

    for (i = 0; i < g_00a69368.queue2Count; i++) {
        if (g_00a69368.queue2[i].flag == 0) {
            lo = g_00a69368.queue2[i].v0;
            hi = g_00a69368.queue2[i].v1;
            if (lo > hi)
                hi += 0x10000;
            for (j = 0; j < g_00a69368.queue2Count; j++) {
                q = &g_00a69368.queue2[j];
                if (i == j)
                    continue;
                if (q->flag != 0)
                    continue;
                olo = q->v0;
                ohi = q->v1;
                if (olo > ohi)
                    ohi += 0x10000;
                IN_RANGE(lo, olo, ohi, li);
                IN_RANGE(hi, olo, ohi, hif);
                keep = hif;
                if (keep && li) {
                    g_00a69368.queue2[i].flag = 1;
                    break;
                }
            }
        }
    }

    r = 0;
    if (g_00a69368.queue2Count != 0)
        r = fn_453560((Entry *)g_00a69368.queue2, g_00a69368.queue2Count);
    return r;
}
