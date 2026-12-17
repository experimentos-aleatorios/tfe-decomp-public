extern unsigned int *g_004b5c58;

int __fastcall t_405fd0(void)
{
    unsigned int i = 0;
    unsigned int v = g_004b5c58[0x19];
    unsigned int hi = v & 0x10000U;
    unsigned int lo = v & 1U;

    do {
        if (lo == 0U) return i;
        if (hi == 0U) return i;
        ++i;
        if (i == 16U) return 0;
        lo = (1U << i) & v;
        hi = (1U << (i + 16U)) & v;
    } while (1);
}
