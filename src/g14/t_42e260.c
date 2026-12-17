/*
 * PORT NOTES:
 * - Target: PC.EXE @ 0x0042e260 (232 B code / 240 B span, GAME TU 14)
 * - Calling convention: __fastcall (tbl in ECX, text in EDX; out, section, idx on stack)
 * - Looks up cached entry string at tbl->entries[idx].str (28-byte stride); on miss,
 *   advances text past (section - 1) '@' delimiters via fn_42e230, counts null entries
 *   up to idx, extracts the corresponding line via fn_42e200 into a 128-byte stack
 *   buffer, and decodes/copies it to out via fn_42df10(buf, out, 1).
 * - Matched byte-for-byte with MSVC 5.0 SP3 /Gr /O2 (`int n = section - 1; while (n--)`
 *   and `idx == i` preserve register/operand order).
 */

typedef struct Entry28 {
    char *str;
    int pad[6];
} Entry28;

typedef struct Table42e260 {
    Entry28 *entries;
    unsigned char count;
} Table42e260;

extern char * __fastcall fn_42e230(char *p);
extern char * __fastcall fn_42e200(char *p, char *dst);
extern void __fastcall fn_42df10(char *src, char *dst, int flag);

char * __fastcall t_42e260(Table42e260 *tbl, char *text, char *out, int section, int idx)
{
    char buf[128];
    Entry28 *p;
    int i;
    int empty_count;
    int n;

    if (!text)
        return 0;
    p = tbl->entries;
    if (!p)
        return 0;
    if (p[idx].str)
        return p[idx].str;

    n = section - 1;
    while (n--) {
        text = fn_42e230(text);
    }

    empty_count = 0;
    for (i = 0; i < (int)tbl->count; i++, p++) {
        if (!p->str)
            empty_count++;
        if (idx == i) {
            if (p->str)
                return p->str;
            do {
                text = fn_42e200(text, buf);
                empty_count--;
            } while (empty_count > 0);
            fn_42df10(buf, out, 1);
            return out;
        }
    }
    return 0;
}
