/* PORT NOTES
 * t_476e00: texture-cache lookup.  __fastcall(this, unused, id).
 * Walks a singly linked list (next at +0x04) from `this`, rejecting nodes
 * flagged removed (+0x18) and matching on id (+0x1c).  A hit looks the cache
 * up by the node index (+0x08); a full miss falls back to the head index.
 * Each slot is 7 ints wide: g_007a18b0[k] is the in-use flag while
 * g_007a1888 overlaid with CacheEntry yields the texture pointer (+0x18) and
 * the removed marker (+0x24).  Returns the texture as an int, or -1.
 */
typedef struct Node {
    int pad00;
    struct Node *next;   /* +0x04 */
    int index;           /* +0x08 */
    int pad0c[3];
    int removed;         /* +0x18 */
    int id;              /* +0x1c */
} Node;

typedef struct CacheEntry {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    void *texture;       /* +0x18 */
    int pad1c;
    int pad20;
    int removed;         /* +0x24 */
} CacheEntry;

extern int g_007a1888[];
extern int g_007a18b0[];
extern char g_004b6cc4[];
extern char g_004b6cf8[];

extern int __cdecl fn_45b2b0(int a1, int a2);

#define CACHE_STRIDE 7

int __fastcall t_476e00(Node *this, int unused, int id)
{
    Node *node = this;
    int k;
    CacheEntry *e;

    (void)unused;
    if (node->removed != 0)
        goto fail;
    if (node == 0)
        goto miss;
    while (node != 0) {
        if (node->removed != 0)
            goto fail;
        if (node->id == id)
            goto found;
        node = node->next;
    }

miss:
    k = this->index * CACHE_STRIDE;
    e = (CacheEntry *)&g_007a1888[k];
    if (((int *)e)[10] == 0)
        fn_45b2b0(0, (int)g_004b6cf8);
    if (e->removed != 0)
        fn_45b2b0(0, (int)g_004b6cc4);
    return (e = (CacheEntry *)e->texture) ? (int)e : -1;
fail:
    return -1;

found:
    k = node->index * CACHE_STRIDE;
    e = (CacheEntry *)&g_007a1888[k];
    if (((int *)e)[10] == 0)
        fn_45b2b0(0, (int)g_004b6cf8);
    if (e->removed != 0)
        fn_45b2b0(0, (int)g_004b6cc4);
    return (e = (CacheEntry *)e->texture) ? (int)e : -1;
}
