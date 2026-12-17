/* PORT NOTES: 0x0042e230, TU 14 (37 B code / 48 B span).
 * Scans string s until '@' (returning pointer past NUL if none found),
 * then advances past the next '\n' and returns the pointer after it.
 * Compiler: MSVC 5.0 SP3 /nologo /Gr /O2 /c; __fastcall s in ECX.
 */
char * __fastcall t_42e230(char *s)
{
    char c;
    for (;;) {
        c = *s++;
        if (c == 0) return s;
        if (c == '@') break;
    }
    if (*s++ == '\n') return s;
    do {
    } while (*s++ != '\n');
    return s;
}
