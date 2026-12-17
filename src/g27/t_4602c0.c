/* PORT NOTES: texture-cache lookup.  g_005db3f8 is a flat int table; each
 * slot is 7 ints wide and fields 6/9/10 are value, removed flag and owner. */
extern char g_004b6cc4[];
extern char g_004b6cf8[];
extern int __cdecl fn_45b2b0(int, const char *, ...);
extern int g_005db3f8[];

typedef struct Node {
    int f00;
    struct Node *next;
    int idx;
    int f0c;
    int f10;
    int f14;
    int f18;
    int removed;
    int key;
} Node;

int __fastcall t_4602c0(Node *self, int unused, int key)
{
    Node *cur = self;
    int *p;
    int idx, n;

    if (cur->removed != 0)
        goto fail;
    while (cur != 0) {
        if (cur->removed != 0)
            goto fail;
        if (cur->key == key)
            goto found;
        cur = cur->next;
    }
    idx = self->idx;
    n = idx * 7;
    p = &g_005db3f8[n];
    if (p[10] == 0)
        fn_45b2b0(0, g_004b6cf8);
    if (p[9] != 0)
        fn_45b2b0(0, g_004b6cc4);
    p = (int *)p[6];
    return p ? (int)p : -1;
found:
    idx = cur->idx;
    n = idx * 7;
    p = &g_005db3f8[n];
    if (p[10] == 0)
        fn_45b2b0(0, g_004b6cf8);
    if (p[9] != 0)
        fn_45b2b0(0, g_004b6cc4);
    p = (int *)p[6];
    return p ? (int)p : -1;
fail:
    return -1;
}
