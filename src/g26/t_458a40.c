/* cand */
short *__fastcall t_458a40(short *src, short *dst)
{
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            dst[i * 3 + j] = src[i + j * 3];
        }
    }
    return dst;
}
