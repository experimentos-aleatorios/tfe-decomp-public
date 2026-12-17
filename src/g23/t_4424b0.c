/*
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004424b0 (50 B code / 64 B span), TU 23 (GAME).
 * - Computes pixel width of NUL-terminated string s via glyph-width table g_004b39e8.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 /nologo /Gr /O2 /c under wibo 1.2.0.
 */
extern unsigned char g_004b39e8[];

short __fastcall t_4424b0(const char *s)
{
    short sum = 0;
    unsigned char c;

    c = (unsigned char)*s;
    s++;
    if (c != 0) {
        do {
            sum += (short)g_004b39e8[c] + 1;
            s++;
            c = (unsigned char)s[-1];
        } while (c != 0);
    }
    return sum;
}
