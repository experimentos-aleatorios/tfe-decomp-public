extern unsigned char g_00a37200[];
extern unsigned char g_00a37204[];
extern int g_00a37238;
extern unsigned char g_00a37246;

unsigned char __cdecl t_4352c0(void)
{
    unsigned char prev;
    short count;
    unsigned char i;

    if (g_00a37204[g_00a37246] == 0)
        return 0;
    if (g_00a37246 == 0)
        prev = 3;
    else
        prev = (unsigned char)(g_00a37246 - 1);
    count = (short)g_00a37238;
    i = 0;
    for (;;) {
        if ((short)i >= count)
            return 1;
        if (g_00a37200[g_00a37246 + i * 4] != g_00a37200[prev + i * 4])
            return 0;
        i++;
    } while ((short)i < count);
    return 1;
}
