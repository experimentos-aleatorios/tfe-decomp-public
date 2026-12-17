/*
 * src/g14/t_42f9e0.c -- Clean C reconstruction of 0x0042f9e0 (128 B span)
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0042f9e0..0x0042fa60 (TU 14, GAME).
 * - Compiler: MSVC 5.0 SP3 CL 11.00.7022 (/nologo /Gr /O2 /c) under wibo 1.2.0.
 * - Verification: 128/128 B span, 0 differing bytes, lawcheck --strict-code CLEAN, PLANT OK.
 */

/*
 * cand.c -- probe r_42f9e0
 */
typedef struct EsiType {
    unsigned char pad0[0x248];
    unsigned char flag_248;
    unsigned char pad1[0x79];
    short count_2c2;
    unsigned char pad2[0x29];
    unsigned char state_2ed;
} EsiType;

typedef struct EdiType {
    unsigned char pad0[0x30];
    unsigned char kind_30;
} EdiType;

extern short g_00a37c50[];

extern void __fastcall fn_430580(EsiType *p);
extern int __stdcall fn_418dd0(int a, EsiType *b);
extern void __fastcall fn_42e740(int a, int b);
extern void __fastcall fn_430790(EsiType *a, int b, int c, int d, void *e);
extern void __fastcall fn_410d10(EsiType *p);
extern void __fastcall fn_42f720(EsiType *p, int v);

int __fastcall t_42f9e0(EsiType *esi, EdiType *edi, int unused)
{
    unsigned char al;

    if (edi->kind_30 == 0x83) {
        al = esi->flag_248;
        esi->state_2ed = 0x14;

        if (al & 1) {
            fn_430580(esi);
        } else {
            int idx = fn_418dd0(0, esi) & 3;
            fn_42e740(g_00a37c50[idx], 0x2666);
        }

        edi = (EdiType *)((unsigned char *)edi + 0x0c);
        fn_430790(esi, 0, 0, 0x25, edi);

        if (esi->count_2c2 > 0) {
            fn_410d10(esi);
            fn_42f720(esi, 0x10);
        }

        return 1;
    }
    return 0;
}
