/*
 * probes/r_4696b0/READABLE.c -- Clean C reconstruction of 0x004696b0
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x004696b0..0x00469740 (TU 28, 135 B code / 144 B span).
 * - Semantics: Counting-sort index build. Clears 256 integer buckets, counts
 *   occurrences of a byte key in g_0073ec10 (stride 0x1c, count g_0079eda0),
 *   computes prefix sums over 256 buckets, then emits sorted record indices
 *   into g_00776c10 by walking the records again and decrementing buckets.
 * - Globals: g_0079eda0 (int count), g_0073ec10 (keyed records, 0x1c stride),
 *   g_00776c10 (int output index array).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: screen.py PASS (differing=0), lawcheck --strict-code CLEAN,
 *   verify.py --plant PLANT OK.
 */

typedef struct KeyRec {
    unsigned char key;
    unsigned char pad[0x1b];
} KeyRec;

extern int g_0079eda0;
extern KeyRec g_0073ec10[];
extern int g_00776c10[];

void __fastcall t_4696b0(void)
{
    int count[256];
    int i;
    int n;

    for (i = 0; i < 256; i++)
        count[i] = 0;

    n = g_0079eda0;
    if (n > 0) {
        KeyRec *p;
        int j;

        p = g_0073ec10;
        j = n;
        do {
            count[p->key]++;
            p++;
        } while (--j);
    }

    for (i = 1; i < 256; i++)
        count[i] += count[i - 1];

    {
        KeyRec *p;
        int j;

        j = 0;
        if (n > 0) {
            p = g_0073ec10;
            do {
                int idx;

                idx = --count[p->key];
                g_00776c10[idx] = j;
                p++;
                j++;
            } while (j < n);
        }
    }
}
