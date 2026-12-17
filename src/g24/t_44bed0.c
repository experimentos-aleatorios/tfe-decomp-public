int __fastcall t_44bed0(short b, short a, int c, int d)
{
    short sa = a;
    short sb = b;
    if (c <= 0x1555) {
        if (d > 0x9c400) {
            c = c / 2;
        }
    }
    if (d < 0x27100) {
        c += c;
    }
    {
        short diff;
        if (sa >= sb) {
            diff = sa - sb;
        } else {
            diff = sa - sb;
            if (diff < (short)0x8000) {
                diff = -diff;
            }
        }
        {
            int ad = abs(diff);
            short ad16 = (short)ad;
            if (ad16 < c) {
                return ad16 ? ad16 : 1;
            }
        }
    }
    return 0;
}
