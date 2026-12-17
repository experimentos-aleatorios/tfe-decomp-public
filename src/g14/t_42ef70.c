/*
 * probes/r_42ef70/cand.c
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042ef70..0x0042efd7 (TU 14).
 * - Loops over 24 entries (stride 0x14) at 0x00a3726e; if fn_42ee70(index) nonzero,
 *   dispatches on entry's first short via jump table (0..3) to fn_42ea50/fn_42ebf0/
 *   fn_42ee50/fn_42ed20. Calls fn_42ef10 first if *g_004b5c58 has bit 0x20000000.
 */

typedef struct Entry42ef70 {
    short kind;
    char pad[18];
} Entry42ef70; /* sizeof == 0x14 */

extern unsigned int *g_004b5c58;
extern Entry42ef70 g_00a3726e[];
extern void __fastcall fn_42ea50(short index);
extern void __fastcall fn_42ebf0(short index);
extern void __fastcall fn_42ed20(short index);
extern void __fastcall fn_42ee50(short index);
extern short __fastcall fn_42ee70(short index);
extern void __fastcall fn_42ef10(void);

void __fastcall t_42ef70(void)
{
    int i;
    Entry42ef70 *p;

    if (*g_004b5c58 & 0x20000000)
        fn_42ef10();

    i = 0;
    p = g_00a3726e;
    while ((int)p < (int)(g_00a3726e + 24)) {
        if (fn_42ee70((short)i)) {
            switch (p->kind) {
            case 0:
                fn_42ea50((short)i);
                break;
            case 1:
                fn_42ebf0((short)i);
                break;
            case 2:
                fn_42ee50((short)i);
                break;
            case 3:
                fn_42ed20((short)i);
                break;
            }
        }
        p++;
        i++;
    }
}