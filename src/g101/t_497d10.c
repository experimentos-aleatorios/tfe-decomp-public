/*
 * probes/r_497d10/READABLE.c -- Clean C reconstruction of 0x00497d10 (133 B + 11 B align)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00497d10..0x00497d9f (TU 101, GAME region).
 * - Semantics: Writes a two-byte escape sequence (0xFF, character code - '0')
 *   into a buffered output stream, calling fn_497da0 first and refilling the
 *   buffer via fn_497ce0 whenever it becomes exhausted.  On success it clears
 *   the stream's per-channel state array (count at aux->countEC, array at
 *   state[0]) and returns 1.  Returns 0 if the setup call or either refill
 *   fails.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 133/133 code bytes, 0 differing bytes, lawcheck --strict-code
 *   CLEAN, and verify.py --plant reported PLANT OK.
 */

typedef struct StreamAux {
    unsigned char pad[0xec];
    int countEC;            /* +0xEC */
} StreamAux;

typedef struct Stream {
    unsigned char *ptr;     /* +0x00 */
    int count;              /* +0x04 */
    unsigned char pad08[0x08];
    int state[1];           /* +0x10, variable length */
    unsigned char pad14[0x0c];
    StreamAux *aux;         /* +0x20 */
} Stream;

extern int __fastcall fn_497da0(Stream *s);
extern int __fastcall fn_497ce0(Stream *s);

int __fastcall t_497d10(Stream *s, int val)
{
    int i;

    if (!fn_497da0(s))
        return 0;

    *s->ptr = 0xff;
    s->ptr++;
    s->count--;
    if (s->count == 0) {
        if (!fn_497ce0(s))
            return 0;
    }

    *s->ptr = (unsigned char)(val - 0x30);
    s->ptr++;
    s->count--;
    if (s->count == 0) {
        if (!fn_497ce0(s))
            return 0;
    }

    for (i = 0; i < s->aux->countEC; i++)
        s->state[i] = 0;

    return 1;
}
