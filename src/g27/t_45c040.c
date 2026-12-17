/*
 * probes/r_45c040/cand.c -- Clean C reconstruction of 0x0045c040
 *
 * PORT NOTES:
 * - Target: PC.EXE VA 0x0045c040 (GAME, TU 27).
 * - Semantics: builds a "path" string from a table of (id1,id2) entries and copies it
 *   into the caller supplied destination buffer.
 * - Globals: g_00a866c4, g_00546afc, g_00a866b0, g_00a864b0, g_00a865b0, g_00a86858.
 */

typedef struct PathEntry {
    char name[256];
    int   id1;
    int   id2;
    int   used;
    int   reserved;
} PathEntry;

extern PathEntry g_00a86858[40];
extern int g_00a866c4;
extern int g_00546afc;
extern int g_00a866b0;
extern char g_00a864b0[];
extern char g_00a865b0[];
extern const char g_004b68e8[];
extern const char g_004b692c[];
extern const char g_004ae96c[];

extern int __fastcall fn_45b650(char *dst, unsigned short *p1, unsigned short *p2, char *buf);
extern void __fastcall fn_471170(char *s);
extern void __fastcall fn_45c270(char *s);
extern void fn_49c8f0(char *dst, const char *fmt, ...);

void __fastcall t_45c040(char *dst)
{
    char buf1[256];
    char buf2[256];
    char buf3[256];
    unsigned short id1, id2;
    unsigned short i;

    if (g_00a866c4 == 0x200)
        return;
    if (g_00546afc == 1)
        return;

    if (fn_45b650(dst, &id2, &id1, buf1)) {
        if (id2 == 0xffff)
            return;
        for (i = 0; i < 0x28; i++) {
            if (g_00a86858[i].used == 1) {
                if (g_00a86858[i].id1 == id2 && g_00a86858[i].id2 == id1) {
                    strcpy(buf2, g_00a86858[i].name);
                    if (buf1[0] != 0) {
                        fn_49c8f0(buf3, g_004b68e8, buf2, '>', buf1);
                    } else {
                        fn_49c8f0(buf3, g_004ae96c, buf2);
                    }
                    break;
                } else {
                    strcpy(buf3, dst);
                }
            }
        }
    } else {
        if (g_00a866b0 == 0xffff) {
            fn_49c8f0(buf3, g_004b68e8, g_00a864b0, '>', dst);
        } else if (g_00a864b0[0] != 0) {
            fn_49c8f0(buf3, g_004b692c, g_00a865b0, '>', g_00a864b0, '>', dst);
        } else {
            fn_49c8f0(buf3, g_004b68e8, g_00a865b0, '>', dst);
        }
    }

    fn_471170(buf3);
    fn_45c270(buf3);

    for (i = 0; buf3[i] != 0; i++) {
        if (buf3[i] == '>')
            buf3[i] = '\\';
    }

    strcpy(dst, buf3);
}