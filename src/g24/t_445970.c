/*
 * Probe r_445970 -- PC.EXE VA 0x00445970 (145 B / 160 B span)
 *
 * PORT NOTES:
 * - __fastcall(ecx=short index, edx=short* out). Returns 1 on success, 0 on
 *   invalid index (-1) or null data pointer.
 * - Looks up entry in g_00a2fa00[index] (stride 0x24). Emits vertex pairs
 *   from entry->field_1c: negate x, copy y. First pair, then
 *   (entry->field_04 & 0xF) more pairs. Source advances by 10 bytes, or by
 *   10 + src[5]*2 when (field_18 & 0xF) is set; field_18 shifts right by 4.
 * - Globals: g_00a2fa00 (entry array base pointer).
 */

typedef struct Entry445970 {
    char pad0[4];
    int field_04;
    char pad08[0x10];
    int field_18;
    short *field_1c;
    char pad20[4];
} Entry445970; /* sizeof == 0x24 */

extern Entry445970 *g_00a2fa00;

int __fastcall t_445970(short index, short *out)
{
    int ret;
    Entry445970 *e;
    short *src;
    int flags;
    int count;
    int i;
    short x;
    short y;

    ret = 1;
    if (index == -1) {
        ret = 0;
        goto done;
    }

    e = &g_00a2fa00[index];
    src = e->field_1c;
    if (src == 0) {
        ret = 0;
        goto done;
    }

    x = src[0];
    flags = e->field_18;
    count = e->field_04;
    y = src[1];
    x = (short)-x;
    *out = x;
    out++;
    count &= 0xF;
    src += 2;
    *out = y;
    out++;

    if (count > 0) {
        i = count;
        ret = count + 1;
        do {
            x = src[0];
            y = src[1];
            x = (short)-x;
            *out = x;
            out++;
            *out = y;
            out++;
            if (flags & 0xF) {
                short extra;
                extra = src[5];
                src = (short *)((char *)src + 10 + (int)extra * 2);
            } else {
                src += 5;
            }
            flags >>= 4;
            i--;
        } while (i != 0);
    }

done:
    return ret;
}