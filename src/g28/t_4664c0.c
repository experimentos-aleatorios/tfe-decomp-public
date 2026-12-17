/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x004664c0 (153 B code / 160 B span)
 * Identity init + shell sort by Rec.self (stride 20).
 */
typedef struct Rec {
    int self;
    int f04;
    int f08;
    int f0C;
    int f10;
} Rec;

extern Rec g_00671618[];
extern int g_0069e25c;
extern int g_00685618[];

void __fastcall t_4664c0(void)
{
    int count;
    int i;
    int k;
    int j;
    int gap;
    int idx;
    int idxGap;

    count = g_0069e25c;
    for (i = 0; i < count; i++) {
        g_00685618[i] = i;
    }

    gap = count >> 1;
    if (gap > 0) {
        do {
            j = gap + 1;
            if (j <= g_0069e25c) {
                do {
                    k = j - gap;
                    if (k > 0) {
                        do {
                            idx = g_00685618[k - 1];
                            idxGap = g_00685618[k + gap - 1];
                            if (g_00671618[idx].self < g_00671618[idxGap].self) {
                                g_00685618[k - 1] = idxGap;
                                g_00685618[k + gap - 1] = idx;
                                k -= gap;
                            } else {
                                k = 0;
                            }
                        } while (k > 0);
                    }
                    j++;
                } while (j <= g_0069e25c);
            }
            gap >>= 1;
        } while (gap > 0);
    }
}
