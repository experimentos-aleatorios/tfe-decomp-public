/*
 * probes/r_40d730/cand.c -- Clean C reconstruction of 0x0040d730
 */

typedef struct Entry40 {
    unsigned short id;
    short value;
    unsigned char pad[4];
} Entry40;

typedef struct B40 {
    unsigned char pad0[3];
    unsigned char count;
    unsigned char pad4;
    unsigned char div;
    unsigned char pad6[14];
    Entry40 *entries;
} B40;

typedef struct A40 {
    unsigned char pad0[0x290];
    short field290;
    unsigned char pad292[0x4a];
    short field2dc;
    unsigned char pad2de[0x46];
    int field324;
    unsigned char pad328[4];
    int field32c;
} A40;

int __fastcall t_40d730(A40 *a, B40 *b, unsigned short a1, unsigned short a2, unsigned short a3)
{
    int count;
    int i;
    unsigned short ax;

    ax = 0;
    count = (unsigned char)b->count;
    for (i = 0; i < count; i++) {
        ax = b->entries[i].id;
        if (ax == a1)
            goto found;
        if (ax == a2)
            break;
        if (ax == a3)
            break;
    }

    if (ax != a1 && ax != a2 && ax != a3)
        return 0;

found:
    a->field290 = (short)i;
    {
        short val = b->entries[i].value;
        short adj;

        a->field2dc = val;
        adj = (short)((val * 100) / (int)b->div);
        a->field324 -= adj;
        a->field32c -= adj;
    }
    return 1;
}