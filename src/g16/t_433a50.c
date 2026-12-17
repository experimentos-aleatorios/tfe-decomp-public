/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00433a50..0x00433bf0 (413 B code / 416 B span), TU 16.
 * - Calling convention: __fastcall(FlagTable *flags, unsigned char kind, short mask, short tmask), ret 0x8.
 * - Claims a free flag slot in a scene-graph flag table. Nodes carry a 1-based
 *   flag slot at +0x46; the table keeps group heads at +0x30 and one 16-bit
 *   bitmask per slot at +0xf0.
 * - Two search strategies: climb the parent chain of group[kind] and probe
 *   children/siblings, or depth-first walk from group[0] with an 8-entry stack.
 * - Note: PC.EXE's `if (node == 0)` branch at 0x433ae6 jumps directly to the
 *   epilogue (0x433bca) skipping `xor eax, eax` (authentic non-void fall-off
 *   on an unreachable path since stack[0] is dereferenced non-null above).
 */
typedef struct TreeNode TreeNode;
typedef struct FlagTable FlagTable;

struct TreeNode {
    TreeNode *parent;              /* +0x00 */
    TreeNode *next;                /* +0x04 */
    TreeNode *prev;                /* +0x08 */
    TreeNode *child;               /* +0x0c */
    unsigned char pad_10[0x36];    /* +0x10 */
    unsigned char slot;            /* +0x46: 1-based flag slot, 0 = none */
};

struct FlagTable {
    unsigned char pad_00[0x30];
    TreeNode *group[48];           /* +0x30 */
    short bits[48];                /* +0xf0 */
};

TreeNode * __fastcall t_433a50(FlagTable *flags, unsigned char kind, short mask, short tmask)
{
    TreeNode *stack[8];
    TreeNode *node;
    TreeNode *p;
    TreeNode **sp;
    TreeNode **q;
    int i;
    int cnt;
    int g;
    int m;
    short b0;

    node = flags->group[kind];
    b0 = flags->bits[0] & mask;
    if (!b0) {
        cnt = 0;
        sp = stack;
        do {
            *sp = node;
            cnt++;
            sp++;
            node = node->parent;
            if (node != 0 && node->slot == 0)
                break;
        } while (node != 0);

        node = stack[0];
        i = 1;
        g = node->slot - 1;
        m = mask;
        if (m & flags->bits[g]) {
            q = &stack[1];
            while (1) {
                if (cnt == i)
                    break;
                i++;
                node = *q++;
                g = node->slot - 1;
                if (!(m & flags->bits[g]))
                    break;
            }
        }
        if (node == 0)
            goto done;
        p = node->child;
        while (p != 0) {
            int pg = p->slot - 1;
            int b = flags->bits[pg];
            if (!(tmask & b)) {
                flags->bits[pg] |= mask;
                return p;
            }
            p = p->child;
        }
        p = node->prev;
        while (p != 0) {
            int pg = p->slot - 1;
            int b = flags->bits[pg];
            if (!(tmask & b)) {
                flags->bits[pg] |= mask;
                return p;
            }
            p = p->prev;
        }
        flags->bits[g] |= mask;
        return node;
    }

    {
        int depth;
        int b2;

        node = flags->group[0];
        depth = 0;
        do {
            if (depth != 0)
                node = stack[--depth];
            do {
                g = node->slot - 1;
                b2 = flags->bits[g];
                if (!(mask & b2)) {
                    flags->bits[g] |= mask;
                    return node;
                }
                if (node->child != 0)
                    stack[depth++] = node->child;
                node = node->next;
            } while (node != 0);
        } while (depth != 0);
        return 0;
    }
done:;
}
