/*
 * probes/r_4752c0/READABLE.c -- Clean C reconstruction of 0x004752c0 (80 B)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004752c0 (TU 31, GAME).
 * - Semantics: Finds the node in a linked list whose [start, start + size)
 *   range contains the given offset. If found and outOffset is non-null,
 *   writes the offset relative to the node start. Returns the node or NULL.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Node {
    struct Node *next;      /* +0x00 */
    unsigned char pad4[4];  /* +0x04 */
    unsigned int size;      /* +0x08 */
    unsigned char padC[4];  /* +0x0C */
    unsigned int start;     /* +0x10 */
} Node;

typedef struct NodeList {
    unsigned int count; /* +0x00 */
    Node *head;         /* +0x04 */
} NodeList;

Node *__fastcall t_4752c0(unsigned int offset, unsigned int *outOffset, NodeList *list)
{
    Node *node;
    unsigned int i;

    if (list == 0)
        return 0;

    for (i = 0, node = list->head; i < list->count; i++) {
        unsigned int start = node->start;
        if (offset >= start && offset < start + node->size) {
            if (outOffset != 0)
                *outOffset = offset - node->start;
            return node;
        }
        node = node->next;
    }

    return 0;
}
