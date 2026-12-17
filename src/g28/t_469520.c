/*
 * PORT NOTES:
 * Target: PC.EXE VA 0x00469520 (95 B, TU 28, GAME)
 * __stdcall, ret $0xe14. Single large by-value argument (0xe14 bytes):
 *   45 entries of 0x50 bytes, followed by int count at +0xe10.
 * Calls fn_45d8a0 if g_006aebf0 is NULL, iterates entries calling fn_469370,
 * then conditionally calls fn_469270. Returns 1.
 */
typedef struct Entry50 {
    char data[0x50];
} Entry50;

typedef struct Arg469520 {
    Entry50 entries[45];
    int count;
} Arg469520;

typedef struct Obj45d8a0 {
    char pad0[4];
    int field4;
    int field8;
} Obj45d8a0;

extern int g_00546ac8;
extern int g_006aebe8;
extern int g_006aebf0;

extern void __fastcall fn_45d8a0(Obj45d8a0 *self);
extern int __fastcall fn_469270(void);
extern void __fastcall fn_469370(void *self, int a, int b);

int __stdcall t_469520(Arg469520 arg)
{
    int j;
    int i;
    char *p;

    if (g_006aebf0 == 0) {
        fn_45d8a0((Obj45d8a0 *)g_006aebe8);
    }

    j = 0;
    if ((unsigned int)arg.count > 0) {
        i = 0;
        p = (char *)&arg;
        do {
            fn_469370(p, 0, i);
            j++;
            i += 10;
            p += 0x50;
        } while ((unsigned int)j < (unsigned int)arg.count);
    }

    if (g_00546ac8 != 0) {
        fn_469270();
    }

    return 1;
}
