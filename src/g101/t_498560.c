/*
 * probes/r_498560/cand.c -- Clean C reconstruction of 0x00498560
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00498560..0x00498600 (TU 101, 154 B code / 160 B span).
 * - Semantics: Emits a two-byte escape sequence (0xFF, param-'0') into an output
 *   buffer when field_0c is zero, advancing/flushing the buffer pointer/counter
 *   via fn_4984e0; then resets per-channel state depending on field_20->field_134.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

typedef struct Inner {
    char pad0[0xec];
    int field_ec;            /* +0xec */
    char padf0[0x44];
    int field_134;           /* +0x134 */
} Inner;

typedef struct BufState {
    char pad0[0x0c];
    int field_0c;
    unsigned char *ptr;      /* +0x10 */
    int count;               /* +0x14 */
    char pad18[8];
    Inner *inner;            /* +0x20 */
    int arr[6];              /* +0x24 .. +0x3b */
    int field_3c;            /* +0x3c */
} BufState;

extern void __fastcall fn_498620(BufState *s, int param);
extern void __fastcall fn_498600(BufState *s);
extern void __fastcall fn_4984e0(BufState *s);

void __fastcall t_498560(BufState *s, int param)
{
    Inner *inner;
    int i;
    int n;

    fn_498620(s, param);
    if (s->field_0c == 0) {
        fn_498600(s);

        *s->ptr = 0xFF;
        s->ptr++;
        s->count--;
        if (s->count == 0) {
            fn_4984e0(s);
        }

        *s->ptr = (unsigned char)(param - 0x30);
        s->ptr++;
        s->count--;
        if (s->count == 0) {
            fn_4984e0(s);
        }
    }

    inner = s->inner;
    if (inner->field_134 == 0) {
        n = inner->field_ec;
        i = 0;
        if (n > 0) {
            int *p = s->arr;
            do {
                *p = 0;
                inner = s->inner;
                i++;
                p++;
            } while (i < inner->field_ec);
        }
    } else {
        s->arr[5] = 0; /* +0x38 */
        s->field_3c = 0;
    }
}
