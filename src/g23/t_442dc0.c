/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00442dc0..0x00442efb (TU 23, GAME), 316 B code / 320 B span.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c).
 */
extern unsigned int *g_004b5c58;

typedef struct MapNode {
    unsigned char pad00[4];
    unsigned int  flags;
    unsigned char pad08[0x14];
} MapNode;

typedef struct MapCursor {
    MapNode      *nodes;
    unsigned char count;
    unsigned char pad05[2];
    unsigned char index;
    unsigned char pad08;
    unsigned char flags;
    unsigned char pad0a[4];
    short         state;
} MapCursor;

int __fastcall t_442dc0(MapCursor *cur, unsigned char mode)
{
    MapCursor *saved;
    MapNode *p;
    MapNode *q;
    int n;
    int i;
    int k;
    unsigned char m;

    m = mode;
    saved = cur;
    p = cur->nodes;
    n = (unsigned char)cur->count;
    if (p == 0)
        return 0;
    if ((g_004b5c58[0] & 0x40000) == 0 && (cur->flags & 0x20) != 0)
        return 0;

    i = 0;
    if (n <= 0)
        return 0;

    while (i < n) {
        if (p->flags & 1) {
            q = p;
            if (m & 4) {
                if (i != 0) {
                    k = i;
                    if (k >= 0) {
                        do {
                            if ((q->flags & 2) != 0 && (q->flags & 1) == 0) {
                                if (saved->flags & 0x20) {
                                    if (saved->state != 0)
                                        return 0;
                                    saved->flags |= 0x40;
                                    saved->state = -22;
                                }
                                p->flags &= ~1u;
                                q->flags |= 1u;
                                saved->index = (unsigned char)k;
                                return 1;
                            }
                            k--;
                            q--;
                        } while (k >= 0);
                    }
                }
            }
            if (m & 8) {
                if (i != n - 1) {
                    k = i;
                    if (k < n) {
                        do {
                            if ((q->flags & 2) != 0 && (q->flags & 1) == 0) {
                                if (saved->flags & 0x20) {
                                    if (saved->state != 0)
                                        return 0;
                                    saved->flags |= 0x80;
                                    saved->state = -2;
                                    return 1;
                                }
                                p->flags &= ~1u;
                                q->flags |= 1u;
                                saved->index = (unsigned char)k;
                                return 1;
                            }
                            k++;
                            q++;
                        } while (k < n);
                    }
                }
            }
        }
        i++;
        p++;
    }

    return 0;
}
