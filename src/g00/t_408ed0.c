/*
 * probes/r_408ed0/DRAFT.c -- Clean C reconstruction of 0x00408ed0 (202 B code / 208 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00408ed0..0x00408fa0 (TU 0, GAME, leaf allocator).
 * - Semantics: Best-fit arena allocator over linked list rooted at g_00a6928c.
 *   Aligns requested `size` up to 4 bytes and adds sizeof(Node) (0x1c); scans
 *   for the node with non-null free_ptr and smallest free_size >= needed; aligns
 *   best->free_ptr to 4 bytes for the new Node, inserts after `best`, sets
 *   data = node + 1, splits remaining free space if best->free_size != needed,
 *   updates stats (g_004c63b4++, g_004c63b8 += size, g_004c63bc -= size), and
 *   returns node->data (or NULL on size == 0 / OOM).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Status: DRAFT (208/208 B span, differing=1 at +0x7a: SIB operand order in
 *   `lea esi, [eax+edi*1]` (38) vs target `lea esi, [edi+eax*1]` (07);
 *   lawcheck --strict-code CLEAN).
 */

typedef struct Node {
    unsigned int block_size;    /* +0x00 */
    void *data;                 /* +0x04 */
    unsigned int req_size;      /* +0x08 */
    unsigned char *free_ptr;    /* +0x0c */
    unsigned int free_size;     /* +0x10 */
    struct Node *prev;          /* +0x14 */
    struct Node *next;          /* +0x18 */
} Node;

extern Node *g_00a6928c;
extern unsigned int g_004c63b4;
extern unsigned int g_004c63b8;
extern unsigned int g_004c63bc;

void * __fastcall t_408ed0(unsigned int size)
{
    Node *p;
    Node *best;
    Node *node;
    unsigned int needed;

    if (size == 0)
        return 0;

    p = g_00a6928c;
    needed = ((size + 3) & ~3u) + sizeof(Node);
    best = 0;

    do {
        if (p->free_ptr != 0 && p->free_size >= needed) {
            if (best == 0 || p->free_size < best->free_size) {
                best = p;
            }
        }
        p = p->next;
    } while (p != 0);

    if (best == 0 || best->free_size < needed)
        return 0;

    node = (Node *)(((unsigned int)best->free_ptr + 3) & ~3u);
    if ((node->next = best->next) != 0) {
        best->next->prev = node;
    }
    best->next = node;
    node->prev = best;
    node->data = node + 1;
    node->req_size = size;
    node->block_size = needed;

    if (best->free_size - needed != 0) {
        unsigned int base = (unsigned int)node;
        node->free_ptr = (unsigned char *)(needed + base);
        node->free_size = best->free_size - needed;
    } else {
        node->free_ptr = 0;
        node->free_size = 0;
    }
    best->free_ptr = 0;
    best->free_size = 0;

    g_004c63b8 += size;
    g_004c63bc -= size;
    g_004c63b4++;

    return node->data;
}
