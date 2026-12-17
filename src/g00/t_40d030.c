typedef struct Node {
    int f0;
    unsigned char count;
    unsigned char pad5[3];
    unsigned char flags;
    unsigned char pad9[7];
    short *table;
    int pad14;
    int pad18;
    void *arrays[1];
} Node;
extern short g_00a69160[];
void __fastcall t_40d030(Node *p, int idx)
{
    int i;
    short *table = p->table;
    if (p->flags & 0x80) {
        unsigned char *s = (unsigned char *)p->arrays[idx];
        short *dst = g_00a69160;
        for (i = 0; i < (int)p->count; i++, dst += 3) {
            unsigned int off = (unsigned int)s[i] * 3;
            dst[0] = table[off];
            dst[1] = table[off + 1];
            dst[2] = table[off + 2];
        }
    } else {
        short *s = (short *)p->arrays[idx];
        short *dst = g_00a69160;
        for (i = 0; i < (int)p->count; i++, dst += 3) {
            unsigned int off = (unsigned int)(int)s[i] * 3;
            dst[0] = table[off];
            dst[1] = table[off + 1];
            dst[2] = table[off + 2];
        }
    }
}
