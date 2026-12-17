/* PORT NOTES:
 * Target: PC.EXE @ 0x0042e200 (40 B code / 48 B span, GAME TU 14)
 * __fastcall: src in ECX, dst in EDX. Returns src.
 * Copies chars from src to dst until NUL, but if CRLF encountered, skips
 * the '\n' and terminates with NUL. Normal end stores c (NUL in bl);
 * initial-empty and CRLF share a literal-zero tail.
 */
char * __fastcall t_42e200(char *src, char *dst)
{
    char c;
    c = *src++;
    if (c == 0) goto zero_end;
    while (c) {
        if (c == '\r' && *src == '\n') {
            src++;
            goto zero_end;
        }
        *dst++ = c;
        c = *src++;
    }
    *dst = c;
    return src;
zero_end:
    *dst = 0;
    return src;
}
