/*
 * probes/r_454cf0/cand.c -- Clean C reconstruction of 0x00454cf0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00454cf0..0x00454d14 (TU 26, GAME).
 * - Semantics: Reverse free-list init. For i from count-1 down to 1,
 *   buf[i] = ((unsigned int)&buf[i-1]) | 3. buf[0] = 0x00FFFFFF.
 * - __fastcall: ecx=buf, edx=count.
 */

unsigned int *__fastcall t_454cf0(unsigned int *buf, int count)
{
    int i;

    for (i = count - 1; i > 0; i--) {
        buf[i] = ((unsigned int)&buf[i - 1]) | 3;
    }
    buf[0] = 0x00FFFFFF;
    return buf;
}
