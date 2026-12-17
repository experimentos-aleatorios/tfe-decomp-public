/*
 * probes/r_459cb0/cand.c -- Clean C reconstruction of 0x00459cb0 (149 B code)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x00459cb0..0x00459d45 (TU 26, GAME).
 * - Semantics: Allocates a new 20-byte entry in g_00545970 indexed by
 *   g_00546944, fills its header fields (mask0=a1, mask1=a2, dword at +4=count),
 *   then for each input value looks it up in the g_00546540 dedup table
 *   (g_00546940 count). If not found, appends it. Stores the table index as a
 *   byte at entry[7+i] (1-based i, after increment). Returns 1.
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 */

extern int g_00546940;
extern int g_00546944;

extern unsigned char g_00545970[];
extern int g_00546540[];

int __cdecl t_459cb0(unsigned char a1, unsigned char a2, int count, int first)
{
    int i;
    unsigned char *entry;
    int idx;
    int *pp;

    idx = g_00546944;
    entry = &g_00545970[idx * 20];
    g_00546944 = idx + 1;
    i = 0;
    pp = &first;
    entry[0] = a1;
    entry[1] = a2;
    *(int *)(entry + 4) = count;

    if (count > 0) {
        do {
            int val;
            int j;
            int found;
            int tableCount;

            tableCount = g_00546940;
            val = *pp;
            pp++;
            found = 0;
            for (j = 0; j < tableCount; j++) {
                if (val == g_00546540[j]) {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                g_00546540[tableCount] = val;
                g_00546940 = tableCount + 1;
            }
            i++;
            entry[7 + i] = (unsigned char)j;
        } while (i < count);
    }

    return 1;
}
