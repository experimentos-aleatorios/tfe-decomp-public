extern int g_004c63e4;

int t_418d80(void)
{
    int x;
    int a;
    int d;
    int c;

    x = g_004c63e4;
    if (x == 0)
        x = 0xbc614e;
    a = x & 0xffff;
    d = x >> 16;
    c = a * 3;
    c <<= 3;
    c -= a;
    c <<= 6;
    c += a;
    a = a + c * 8;
    c = d;
    c <<= 5;
    c += d;
    a = a * 5;
    c = c * 5;
    c = d + c * 4;
    c = c * 5;
    d = (d + c * 2) << 16;
    a -= d;
    g_004c63e4 = a;
    return a >> 8;
}
